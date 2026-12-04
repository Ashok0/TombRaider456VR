#include "ControllerBodyAnchor.h"
#include <cstdio>
#include <cstdlib>
using namespace tr::firstperson;
int checks=0;
void Check(bool ok,const char* message){++checks;if(!ok){std::printf("FAIL: %s\n",message);std::exit(1);}}
struct Sample {Vec eye,forward;Basis bases[3];};
// Independent two-lever fixture: rotate a 15 cm forward / 8 cm up eye around
// the stationary neck. This models real headset arcs, unlike rotating a pose
// matrix while leaving the eye's position fixed in space.
Sample Pose(Vec pivot,float yaw,float pitch,float roll) {
    Vec f{std::sin(yaw)*std::cos(pitch),std::sin(pitch),std::cos(yaw)*std::cos(pitch)};
    Vec u{-std::sin(yaw)*std::sin(pitch),std::cos(pitch),-std::cos(yaw)*std::sin(pitch)};
    Vec r{std::cos(yaw),0,-std::sin(yaw)};
    Vec up=Add(Scale(u,std::cos(roll)),Scale(r,std::sin(roll)));
    Vec right=Sub(Scale(r,std::cos(roll)),Scale(u,std::sin(roll)));
    Sample s{};s.forward=f;s.eye=Add(pivot,Add(Scale(f,.15f),Scale(up,.08f)));
    s.bases[0]={{{right.x,up.x,-f.x},{right.y,up.y,-f.y},{-right.z,-up.z,f.z}}};
    return s;
}
int main() {
    const Vec invalid{NAN,NAN,NAN};
    for(int hz:{60,90,120})for(int direction:{-1,1})for(bool travel:{false,true}) {
        ControllerBodyAnchor a;Vec initial{},initialMesh{};float height=0;
        const Vec model{.025f,0,.144f};
        for(int n=0;n<=hz*12;++n) {
            const float t=n/float(hz),yaw=direction*t*1.7f;
            const float pitch=-.6f+.55f*std::cos(t*2),roll=.3f*std::sin(t*1.4f);
            const Vec move=travel?Vec{.3f*std::sin(t),0,.25f*std::sin(t*.7f)}:Vec{};
            const Sample s=Pose(Add({3,1.7f,4},move),yaw,pitch,roll);
            const float rightYaw=std::atan2(s.bases[0].r[2][0],s.bases[0].r[0][0]);
            a.Update(n+1,t,s.eye,invalid,invalid,0,yaw,true,false,yaw,.15f,s.forward,0,true,rightYaw,s.bases);
            // Lara's rendered eye: one neutral neck length in front of the
            // player's (fixed) neck pivot along HER facing, at every pitch/roll.
            (void)model;
            const Vec laraEye=Flat(Sub(s.eye,a.MeshOffset(a.yaw)));
            const Vec neck=Flat(Sub(a.head,a.neckReference));
            if(n==0){initial=a.head;initialMesh=neck;height=a.height;}
            Check(Length(Flat(Sub(Sub(a.head,initial),move)))<2.e-6f,"neck center preserves translation during yaw/pitch/roll");
            Check(Length(Flat(Sub(Sub(neck,initialMesh),move)))<2.e-6f,"rendered head turns about the fixed neck pivot through multiple 360s");
            Check(Length(Sub(laraEye,Add(neck,YawVector({0,0,.15f},a.yaw))))<2.e-6f,"Lara's eye stays one neck length ahead of the pivot along her facing");
            Check(a.height==height && a.head.y==height,"pivot correction never owns vertical calibration");
            // Controllers are invalid here: the head-only fallback follows a
            // continuous spin but stays inside the neck slack.
            Check(std::fabs(BodyAngle(a.heading.target-a.turn.gaze))<=BodyTurnDetector::Settings{}.untrackedSlack+1.e-4f,"head-only turn followed within the neck slack");
            if(!travel)Check(!a.translating,"looking down/across sides does not manufacture walking");
        }
        const float turn=.8f;
        const Sample s=Pose({3,1.7f,4},.7f,-.9f,.2f);
        a.Update(100000,12.01,s.eye,invalid,invalid,0,.7f,true,false,.7f,.15f,s.forward,0,true,.7f,s.bases);
        // Virtual yaw cannot change the user's physical neck reference.
        const Vec old=a.offset;
        a.Update(100001,12.02,s.eye,invalid,invalid,turn,.7f,true,false,.7f,.15f,s.forward,0,true,.7f,s.bases);
        Check(Length(Sub(a.offset,old))<1.e-6f,"stick yaw leaves physical neck correction unchanged");
        a.Reset();a.Update(100002,13.02,s.eye,invalid,invalid,turn,.7f,true,false,.7f,.15f,s.forward,0,true,.7f,s.bases);
        Check(Length(a.offset)==0,"recenter captures new neutral lever without a positional pop");
    }
    for(int hz:{60,90,120}) {
        ControllerBodyAnchor a;Vec start{},reference{};
        const float facing=.7f;
        for(int n=0;n<hz*12;++n) {
            const float t=n/float(hz);
            const Vec travel{.3f*std::sin(t),0,.2f*std::sin(t*.7f)};
            const auto p=Pose(Add({3,1.7f,4},travel),facing,-.9f-.3f*std::sin(t),.4f*std::sin(t*2));
            const float base=BodyAngle(t*.8f),rightYaw=std::atan2(p.bases[0].r[2][0],p.bases[0].r[0][0]);
            a.Update(n+1,t,p.eye,invalid,invalid,base,facing,true,false,facing,.15f,p.forward,0,true,rightYaw,p.bases);
            if(n==0){start=a.head;reference=a.neckReference;}
            Check(std::fabs(BodyAngle(a.yaw-facing))<1.e-6f,"downward nod/roll cannot rotate body heading");
            Check(Length(Sub(a.neckReference,reference))==0,"physical reference independent of virtual turn history");
            Check(Length(Flat(Sub(Sub(a.head,start),travel)))<2.e-6f,"walking remains centered through continuous virtual turns and head tilt");
        }
    }
    std::printf("PASS: %d geometric neck-pivot checks\n",checks);
}
