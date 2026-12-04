#include "ControllerBodyAnchor.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <array>
#include <vector>
using namespace tr::firstperson;
int main(int argc,char** argv) {
    if(argc!=3)return 2;const bool mirror=false;FILE* output=nullptr;fopen_s(&output,argv[2],"wb");if(!output)return 2;bool header=false;std::vector<roomscale::Pose> history;FILE* f=nullptr;fopen_s(&f,argv[1],"r");if(!f)return 2;
    std::map<unsigned long long,std::array<tr::motiongun::Basis,3>> bases;
    char basisLine[4096];while(fgets(basisLine,sizeof(basisLine),f)) {
        if(strncmp(basisLine,"body-basis: ",12))continue;
        unsigned long long serial;char device[32];tr::motiongun::Basis b;
        if(sscanf(basisLine+12,"%llu %31s %f %f %f %f %f %f %f %f %f",&serial,device,&b.r[0][0],&b.r[0][1],&b.r[0][2],&b.r[1][0],&b.r[1][1],&b.r[1][2],&b.r[2][0],&b.r[2][1],&b.r[2][2])==11)
            bases[serial][!strcmp(device,"head")?0:!strcmp(device,"left")?1:2]=b;
    } rewind(f);
    ControllerBodyAnchor anchor;BodyFollower follower;BodyFollowSettings settings;char line[4096];int accepted=0,newSteps=0;float maxTurnShift=0;
    while(fgets(line,sizeof(line),f)) {
        if(!strncmp(line,"body-input-reset",16)){history.clear();anchor.Reset();follower.Reset();continue;}
        if(strncmp(line,"body-input: ",12))continue;
        unsigned long long frame;double time;float base,body,yaw,neck;int tracked,walking;Vec eye,left,right,forward;
        if(sscanf(line+12,"%llu %lf %f %f %d %d %f %f %f %f %f %f %f %f %f %f %f %f %f %f",&frame,&time,&base,&body,&tracked,&walking,&yaw,&neck,&eye.x,&eye.y,&eye.z,&left.x,&left.y,&left.z,&right.x,&right.y,&right.z,&forward.x,&forward.y,&forward.z)!=20)return 3;
        const char* drop=strstr(line," drop="),*orientation=strstr(line," orientation-yaw=");
        float orientationYaw=orientation?float(atof(orientation+17)):NAN;
        auto frameBases=bases.count(frame)?bases[frame]:std::array<tr::motiongun::Basis,3>{};
        if(mirror){eye.x=-eye.x;left.x=-left.x;right.x=-right.x;forward.x=-forward.x;std::swap(left,right);
            std::swap(frameBases[1],frameBases[2]);for(auto& b:frameBases)for(int i=0;i<3;++i)for(int j=0;j<3;++j)if((i==0)!=(j==0))b.r[i][j]=-b.r[i][j];
            base=-base;body=-body;yaw=-yaw;orientationYaw=-orientationYaw;}
        const Vec old=anchor.head;const bool valid=anchor.valid;
        if(follower.valid) body=BodyAngle(follower.yaw-follower.base);
        anchor.Update(frame,time,eye,left,right,base,body,tracked,walking,yaw,neck,forward,drop?float(atof(drop+6)):0,true,orientationYaw,bases.count(frame)?frameBases.data():nullptr);
        follower.Update(frame,time,base,base+body,base+yaw,{},{},walking,settings,anchor.head,false,true,0,anchor.held,true,anchor.heading.active?BodyAngle(base+anchor.heading.target):NAN,anchor.rotating);
        if(!std::isfinite(anchor.head.x+anchor.head.z+follower.yaw))return 9;
        accepted+=anchor.translating;
#ifndef BASELINE
        newSteps+=anchor.motion.mode==roomscale::Mode::Step;
#endif
        if(valid && !walking && !anchor.translating)maxTurnShift=std::max(maxTurnShift,Length(Flat(Sub(anchor.head,old))));
        const auto pose=anchor.motion.previous;std::vector<float> features;
        const auto ratio=[](float a,float b){return std::clamp(a/std::max(.001f,b),-8.f,8.f);};
        for(double age:{.12,.35,.7,1.4}){
            const roomscale::Pose* ref=&pose;double best=1e9;
            for(auto it=history.rbegin();it!=history.rend();++it){const double elapsed=time-it->time;if(elapsed>1.6)break;if(std::fabs(elapsed-age)<best){best=std::fabs(elapsed-age);ref=&*it;}}
            const Vec h=Flat(Sub(pose.eye,ref->eye)),l=Flat(Sub(pose.point[1],ref->point[1])),r=Flat(Sub(pose.point[2],ref->point[2]));
            const float hd=Length(h),ld=Length(l),rd=Length(r),mid=Length(Scale(Add(l,r),.5f));
            const auto fit=roomscale::Fit(*ref,pose);roomscale::PivotSolver solver;roomscale::PlanarArc arc;arc.AddPose(*ref);
            for(auto it=history.rbegin();it!=history.rend() && it->time>ref->time;++it){solver.AddPose(*ref,*it);arc.AddPose(*it);}solver.AddPose(*ref,pose);arc.AddPose(pose);const auto pivot=solver.Solve();const auto circular=arc.Solve();
            const float headTurn=BodyAngle(pose.headYaw-ref->headYaw),pairTurn=BodyAngle(roomscale::PairYaw(pose)-roomscale::PairYaw(*ref));
            const float travel=(hd+ld+rd)/3;
            const float hl=ratio(Dot(h,l),hd*ld),hr=ratio(Dot(h,r),hd*rd);
            const float values[]={hd,Length(Flat(Sub(pose.point[0],ref->point[0]))),std::min(ld,rd),std::max(ld,rd),mid,
                ratio(mid,hd),ratio(Dot(h,Scale(Add(l,r),.5f)),Dot(h,h)),std::min(hl,hr),std::max(hl,hr),
                std::fabs(headTurn),std::fabs(pairTurn),std::fabs(BodyAngle(pairTurn-headTurn)),std::fabs(fit.yaw),fit.angle,
                ratio(fit.error,travel),ratio(pivot.error,pivot.travel),pivot.relative.y,Length(Flat(pivot.relative)),
                std::fabs(pose.eye.y-ref->eye.y),std::min(std::fabs(pose.point[1].y-ref->point[1].y),std::fabs(pose.point[2].y-ref->point[2].y)),
                std::max(std::fabs(pose.point[1].y-ref->point[1].y),std::fabs(pose.point[2].y-ref->point[2].y)),
                std::fabs(Length(Flat(Sub(pose.point[2],pose.point[1])))-Length(Flat(Sub(ref->point[2],ref->point[1])))),
                std::min(8.f,circular.radius),std::min(8.f,circular.error),circular.spread,ratio(circular.error,travel)};
            features.insert(features.end(),std::begin(values),std::end(values));
        }
        features.push_back(std::fabs(pose.orientation[0].r[1][2]));features.push_back(std::fabs(pose.orientation[0].r[1][0]));
        if(!header){const unsigned size=unsigned(features.size());fwrite(&size,sizeof(size),1,output);header=true;}
        fwrite(&frame,sizeof(frame),1,output);fwrite(&time,sizeof(time),1,output);fwrite(features.data(),sizeof(float),features.size(),output);
        history.push_back(pose);
    }
    fclose(output);
}
