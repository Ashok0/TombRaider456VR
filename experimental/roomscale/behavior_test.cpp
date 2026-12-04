#include "legacy/ControllerBodyAnchor.h"
#include <cstdio>
#include <cmath>
#include <limits>
using namespace tr::firstperson;
int failures=0,checks=0;
void Check(bool ok,const char* why){++checks;if(!ok){++failures;std::printf("FAIL: %s\n",why);}}
struct Driver {
    ControllerBodyAnchor a;uint64_t serial=0;double now=0;float base=0;
    void Feed(Vec travel,float body,float look,double dt,bool tracked=true) {
        now+=dt;const Vec neck=Add({0,1.7f,0},travel),forward=YawVector({0,0,1},look);
        const Vec eye=Add(neck,Scale(forward,.15f));
        a.Update(++serial,now,eye,Add(YawVector({-.2f,1.1f,.3f},body),travel),
            Add(YawVector({.2f,1.1f,.3f},body),travel),base,a.valid?a.motion.facing:body,
            tracked,false,look,.15f,forward,0,true,look);
    }
};
int main(){
    for(int hz:{60,90,120})for(float direction:{0.f,1.57079633f,3.14159265f,4.71238898f})for(float speed:{.1f,.4f}) {
        Driver d;const double dt=1./hz;d.Feed({},0,0,dt);const Vec start=d.a.head;
        for(int i=1;i<=hz;++i)d.Feed({},direction*i/hz,direction*i/hz,dt);
        Check(Length(Flat(Sub(d.a.head,start)))<.00001f,"in-place turn preserves the body position");
        if(direction>0)Check(std::fabs(BodyAngle(d.a.motion.facing-direction))<.08f,"turn reaches its facing");
        for(int i=1;i<=hz;++i)d.Feed({},direction,direction+.7f*std::sin(i*6.2831853f/hz),dt);
        Check(Length(Flat(Sub(d.a.head,start)))<.00001f,"immediate post-turn glance preserves position");
        Check(std::fabs(BodyAngle(d.a.motion.facing-direction))<.08f,"glance preserves body facing");
        Vec travel{};
        for(int i=1;i<=hz*2;++i){travel=YawVector({speed*i/hz,0,0},direction);d.Feed(travel,direction,direction,dt);}
        if(Length(Flat(Sub(Sub(d.a.head,start),travel)))>=.025f)std::printf("step hz=%d dir=%.2f speed=%.2f error=(%.4f %.4f) origin=(%.4f %.4f)\n",hz,direction,speed,d.a.head.x-start.x-travel.x,d.a.head.z-start.z-travel.z,d.a.motion.stepOrigin.pose.eye.x,d.a.motion.stepOrigin.pose.eye.z);
        Check(Length(Flat(Sub(Sub(d.a.head,start),travel)))<.025f,"step after glance is consumed in all four directions");
        const Vec finish=d.a.head;
        for(int i=1;i<=hz;++i)d.Feed(travel,direction,direction+.7f*std::sin(i*6.2831853f/hz),dt);
        Check(Length(Flat(Sub(d.a.head,finish)))<.00001f,"stopped step followed by glance stays planted");
        Check(d.a.head.y==start.y,"horizontal estimator does not alter camera height");
    }
    // Repeated turns must keep their absolute heading through pauses/glances.
    for(int hz:{60,90,120}) {
        Driver d;d.Feed({},0,0,1./hz);float facing=0;
        for(int segment=0;segment<8;++segment){
            for(int i=1;i<=hz;++i)d.Feed({},facing+1.1f*i/hz,facing+1.1f*i/hz,1./hz);
            facing+=1.1f;
            Check(std::fabs(BodyAngle(d.a.motion.facing-facing))<.08f,"successive body turns retain accumulated heading across angle wrap");
            for(int i=1;i<=hz;++i)d.Feed({},facing,facing+.5f*std::sin(i*6.2831853f/hz),1./hz);
            Check(std::fabs(BodyAngle(d.a.motion.facing-facing))<.08f,"intervening glances do not erase prior turn history");
        }
    }
    // Slow turns must accumulate angle over more than a short evidence window.
    for(int hz:{60,90,120})for(float speed:{.075f,.15f,.5f}) {
        roomscale::Estimator estimator;roomscale::Pose origin;
        origin.eye={0,1.7f,.15f};origin.point[0]={0,1.7f,0};
        origin.point[1]={-.2f,1.1f,.3f};origin.point[2]={.2f,1.1f,.3f};
        origin.oriented=true;for(auto& basis:origin.orientation)basis=IdentityBasis();
        estimator.Capture(origin,origin.eye,0);
        const int frames=int(hz/speed);
        for(int i=1;i<=frames;++i){
            const float angle=speed*i/hz;auto pose=origin;pose.time=double(i)/hz;pose.headYaw=angle;
            pose.eye=YawVector(origin.eye,angle);
            for(int d=0;d<3;++d){
                pose.point[d]=YawVector(origin.point[d],angle);
                pose.orientation[d]={{{std::cos(angle),0,-std::sin(angle)},{0,1,0},{std::sin(angle),0,std::cos(angle)}}};
            }
            // Independent millimetre controller movement during a real turn.
            pose.point[1].x+=.002f*std::sin(float(pose.time)*17);
            pose.point[2].z+=.002f*std::sin(float(pose.time)*13);
            estimator.Update(pose);
        }
        Check(std::fabs(BodyAngle(estimator.facing-speed*frames/hz))<.0873f,"slow noisy turn retains facing within five degrees");
        Check(Length(Sub(estimator.position,origin.eye))<.00001f,"slow noisy turn cannot translate the planted root");
    }
    Driver d;d.Feed({},0,0,.01);d.Feed({},0,0,.01,false);
    Check(!d.a.valid,"tracking loss clears estimator");d.Feed({.2f,0,.1f},0,0,.01);
    Check(d.a.valid && !d.a.translating,"reacquisition captures without inventing travel");
    auto a=d.a;Basis bases[3]={IdentityBasis(),IdentityBasis(),IdentityBasis()};bases[1].r[1][1]=NAN;
    a.Update(99,2,{0,1.7f,0},{-.2f,1,.3f},{.2f,1,.3f},0,0,true,false,0,.15f,{0,0,1},0,true,0,bases);
    Check(!a.valid,"invalid orientation cannot poison the fit");
    std::printf("%s: %d analytic behavior checks, %d failures\n",failures?"FAIL":"PASS",checks,failures);
    return failures?1:0;
}
