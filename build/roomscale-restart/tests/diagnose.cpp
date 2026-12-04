#include "ControllerBodyAnchor.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <array>
#include <deque>
using namespace tr::firstperson;
int main(int argc,char** argv) {
    FILE* f=nullptr;fopen_s(&f,argv[1],"r");if(!f)return 2;
    std::map<unsigned long long,std::array<tr::motiongun::Basis,3>> bases;
    char basisLine[4096];while(fgets(basisLine,sizeof(basisLine),f)) {
        if(strncmp(basisLine,"body-basis: ",12))continue;
        unsigned long long serial;char device[32];tr::motiongun::Basis b;
        if(sscanf(basisLine+12,"%llu %31s %f %f %f %f %f %f %f %f %f",&serial,device,&b.r[0][0],&b.r[0][1],&b.r[0][2],&b.r[1][0],&b.r[1][1],&b.r[1][2],&b.r[2][0],&b.r[2][1],&b.r[2][2])==11)
            bases[serial][!strcmp(device,"head")?0:!strcmp(device,"left")?1:2]=b;
    } rewind(f);
    std::deque<roomscale::Pose> history;ControllerBodyAnchor anchor;BodyFollower follower;BodyFollowSettings settings;char line[4096];int accepted=0,newSteps=0;float maxTurnShift=0;
    while(fgets(line,sizeof(line),f)) {
        if(!strncmp(line,"body-input-reset",16)){anchor.Reset();follower.Reset();continue;}
        if(strncmp(line,"body-input: ",12))continue;
        unsigned long long frame;double time;float base,body,yaw,neck;int tracked,walking;Vec eye,left,right,forward;
        if(sscanf(line+12,"%llu %lf %f %f %d %d %f %f %f %f %f %f %f %f %f %f %f %f %f %f",&frame,&time,&base,&body,&tracked,&walking,&yaw,&neck,&eye.x,&eye.y,&eye.z,&left.x,&left.y,&left.z,&right.x,&right.y,&right.z,&forward.x,&forward.y,&forward.z)!=20)return 3;
        const char* drop=strstr(line," drop="),*orientation=strstr(line," orientation-yaw=");
        roomscale::Pose pose;pose.eye=eye;pose.point[0]=Sub(eye,Scale(forward,neck));pose.point[1]=left;pose.point[2]=right;pose.time=time;pose.headYaw=orientation?float(atof(orientation+17)):yaw;
        if(bases.count(frame)){pose.oriented=true;for(int i=0;i<3;++i)pose.orientation[i]=bases[frame][i];}
        while(history.size()>1 && history[1].time<time-.3)history.pop_front();
        if(history.size() && time-history.front().time>.2){
            const auto& a=history.front();auto fit=roomscale::Fit(a,pose);
            Vec d=Sub(fit.Apply(a.point[0]),a.point[0]),k=Sub(Transform(fit.rotation,{0,1,0}),Vec{0,1,0});
            float depth=Dot(d,k)/std::max(.000001f,Dot(k,k));Vec residual=Sub(d,Scale(k,std::clamp(depth,0.f,2.2f)));
            printf("%llu %.6f %.6f %.6f %.6f %.6f %.6f %.6f %.6f %.6f %.6f %.6f %.6f %.6f %.6f\n",frame,fit.error,fit.angle,fit.yaw,Length(Flat(d)),depth,Length(Flat(residual)),d.x,d.y,d.z,k.x,k.y,k.z,Length(Flat(Sub(pose.eye,a.eye))),roomscale::Angle(pose.headYaw-a.headYaw));
        }
        history.push_back(pose);
        const Vec old=anchor.head;const bool valid=anchor.valid;
        if(follower.valid) body=BodyAngle(follower.yaw-follower.base);
        anchor.Update(frame,time,eye,left,right,base,body,tracked,walking,yaw,neck,forward,drop?float(atof(drop+6)):0,true,orientation?float(atof(orientation+17)):NAN,bases.count(frame)?bases[frame].data():nullptr);
        follower.Update(frame,time,base,base+body,base+yaw,{},{},walking,settings,anchor.head,false,true,0,anchor.held,true,anchor.heading.active?BodyAngle(base+anchor.heading.target):NAN,anchor.rotating);
        if(!std::isfinite(anchor.head.x+anchor.head.z+follower.yaw))return 9;
        accepted+=anchor.translating;
#ifndef BASELINE
        newSteps+=anchor.motion.mode==roomscale::Mode::Step;
#endif
        if(valid && !walking && !anchor.translating)maxTurnShift=std::max(maxTurnShift,Length(Flat(Sub(anchor.head,old))));
        if(false) printf("%llu %.4f %.4f %.4f %.4f %d %d %.6f\n",frame,eye.x,eye.z,anchor.head.x,anchor.head.z,anchor.translating,anchor.rotating,BodyAngle(follower.yaw-follower.base));
    }
    printf("accepted %d shared %d maximum nonwalking shift %.6f\n",accepted,newSteps,maxTurnShift);
}
