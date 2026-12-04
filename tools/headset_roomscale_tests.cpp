#include "ControllerBodyAnchor.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
using namespace tr::firstperson;
int checks=0;
void Check(bool ok,const char* message) {++checks;if(!ok){std::printf("FAIL: %s\n",message);std::exit(1);}}
int main(int argc,char** argv) {
    const Vec invalid{NAN,NAN,NAN};
    for(int hz:{60,90,120}) {
        ControllerBodyAnchor anchor;BodyFollower follower;BodyFollowSettings settings;
        for(int n=0;n<hz*8;++n) {
            const float t=n/float(hz),look=.6f*std::sin(t*2);
            const Vec eye{3+.4f*std::sin(t),1.7f+.2f*std::sin(t*3),4+.35f*std::cos(t)};
            const float body=follower.valid?BodyAngle(follower.yaw-follower.base):0;
            anchor.Update(n+1,t,eye,invalid,invalid,0,body,true,n>hz*3 && n<hz*4,look,0);
            Check(anchor.valid && Length(Flat(Sub(anchor.head,eye)))<1.e-6f,"all horizontal travel follows HMD despite invalid controllers");
            Check(anchor.offset.x==0 && anchor.offset.z==0,"no second displacement or retained classification offset");
            Check(anchor.height==1.7f && anchor.head.y==1.7f,"horizontal adapter cannot change captured height");
            // No controller evidence: a 34-degree head sway is indistinguishable
            // from a glance, so Lara holds her facing inside the neck slack.
            Check(std::fabs(BodyAngle(anchor.heading.target-look))<=BodyTurnDetector::Settings{}.untrackedSlack+1.e-4f,
                "without controllers, head-only motion stays inside the neck slack");
            follower.Update(n+1,t,0,look,look,{},{},false,settings,{},false,true,0,anchor.held,true,
                anchor.heading.active?anchor.heading.target:NAN,anchor.rotating,true);
            Check(std::fabs(BodyAngle(follower.yaw-anchor.heading.target))<.05f || anchor.heading.active,
                "rendered body settles on the heading target without seconds of delay");
        }
        // Pure yaw at a fixed headset position cannot invent horizontal motion.
        const Vec fixed{3,1.7f,4};anchor.Reset();
        for(int n=0;n<hz*4;++n) {
            float yaw=BodyAngle(n/float(hz)*2);
            anchor.Update(n+1,n/double(hz),fixed,invalid,invalid,0,0,true,false,yaw,0);
            Check(!anchor.translating && anchor.held,"fixed HMD translation remains fixed through multiple turns");
            // Zero neck length: Lara's eye must sit exactly on the camera at
            // every facing. Any yaw dependence is the camera orbiting her head.
            Check(Length(Flat(anchor.MeshOffset(anchor.yaw)))<1.e-5f && Length(Flat(anchor.MeshOffset(yaw)))<1.e-5f,
                "pure yaw cannot orbit the camera off Lara's eye");
        }
        anchor.Update(10000,10,fixed,{}, {},1,1,true,false,0);
        Check(Length(Flat(Sub(anchor.head,fixed)))==0 && anchor.offset.x==0,"artificial turn cannot manufacture physical travel");
        anchor.Update(10001,10.01,fixed,{}, {},1,1,false,false,0);
        Check(!anchor.valid,"HMD tracking loss resets state");
        anchor.Update(10002,10.02,{20,2,30},invalid,invalid,1,1,true,false,0);
        Check(anchor.valid && !anchor.translating && anchor.height==2,"tracking recovery recaptures without accumulating a teleport");
        anchor.Update(10003,10.03,invalid,{}, {},1,1,true,false,0);
        Check(!anchor.valid,"nonfinite HMD data is rejected");
    }
    // Replay the head pose, including roll. The pivot plus the eye lever must
    // retain the entire raw pose; only the pivot belongs to physical walking.
    int frames=0;
    for(int file=1;file<argc;++file)for(bool mirror:{false,true}) {
        FILE* f=nullptr;fopen_s(&f,argv[file],"r");Check(f!=nullptr,"recording opens");
        ControllerBodyAnchor anchor,withoutHands;char line[4096];
        std::map<unsigned long long,Basis> headBases;
        while(fgets(line,sizeof(line),f)) {
            unsigned long long frame;Basis b;
            if(sscanf(line,"body-basis: %llu head %f %f %f %f %f %f %f %f %f",&frame,
                &b.r[0][0],&b.r[0][1],&b.r[0][2],&b.r[1][0],&b.r[1][1],&b.r[1][2],&b.r[2][0],&b.r[2][1],&b.r[2][2])==10)
                headBases[frame]=b;
        }
        rewind(f);
        while(fgets(line,sizeof(line),f)) {
            if(!std::strncmp(line,"body-input-reset",16)){anchor.Reset();withoutHands.Reset();continue;}
            if(std::strncmp(line,"body-input: ",12))continue;
            unsigned long long frame;double time;float base,body,yaw,neck;int tracked,walking;Vec eye,left,right,forward;
            Check(sscanf(line+12,"%llu %lf %f %f %d %d %f %f %f %f %f %f %f %f %f %f %f %f %f %f",&frame,&time,&base,&body,&tracked,&walking,&yaw,&neck,&eye.x,&eye.y,&eye.z,&left.x,&left.y,&left.z,&right.x,&right.y,&right.z,&forward.x,&forward.y,&forward.z)==20,"recording parses");
            const char* orientation=std::strstr(line," orientation-yaw=");
            float look=orientation?float(std::atof(orientation+17)):yaw;
            Basis bases[3]{};const bool oriented=headBases.count(frame)!=0;
            if(oriented)bases[0]=headBases[frame];
            if(mirror){eye.x=-eye.x;left.x=-left.x;right.x=-right.x;forward.x=-forward.x;base=-base;body=-body;yaw=-yaw;look=-look;
                for(int i=0;i<3;++i)for(int j=0;j<3;++j)if((i==0)!=(j==0))bases[0].r[i][j]=-bases[0].r[i][j];}
            anchor.Update(frame,time,eye,left,right,base,body,tracked,walking,yaw,neck,forward,0,true,look,oriented?bases:nullptr);
            withoutHands.Update(frame,time,eye,invalid,invalid,base,body,tracked,walking,yaw,neck,forward,0,true,look,oriented?bases:nullptr);
            if(anchor.valid) {
                Check(Length(Flat(Sub(Add(anchor.head,anchor.offset),eye)))<1.e-6f,"body pivot plus eye lever retains complete tracked displacement");
                const Vec fwd=oriented?Vec{-bases[0].r[0][2],-bases[0].r[1][2],bases[0].r[2][2]}:forward;
                (void)fwd;
                // Glance vs turn is judged by BodyTurnDetector (see
                // body_turn_detector_tests). Without hands, facing stays
                // within the neck slack of the gaze.
                Check(std::fabs(BodyAngle(withoutHands.yaw-withoutHands.turn.gaze))<=BodyTurnDetector::Settings{}.untrackedSlack+1.e-4f,
                    "without controllers, recorded facing stays inside the neck slack");
                Check(Length(Sub(anchor.head,withoutHands.head))==0,"hand motion/tracking cannot alter roomscale position");
            }
            ++frames;
        }
        fclose(f);
    }
    std::printf("PASS: %d headset roomscale checks, %d recorded frames including mirrors\n",checks,frames);
}
