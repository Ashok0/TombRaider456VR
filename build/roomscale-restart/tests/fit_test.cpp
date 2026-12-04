#include "RoomscaleMotion.h"
#include <cstdio>
#include <cstdlib>
using namespace tr::firstperson;using namespace tr::firstperson::roomscale;using namespace tr::motiongun;
void Check(bool ok,const char* why){if(!ok){std::printf("FAIL: %s\n",why);std::exit(1);}}
int main(){
 for(bool oriented:{false,true})for(float angle:{-1.2f,-.3f,0.f,.3f,1.2f})for(Vec delta:{Vec{},Vec{.2f,0,-.4f},Vec{-.3f,.1f,.2f}}){
  Pose a,b;a.point[0]={0,1.7f,0};a.point[1]={-.2f,1.2f,.3f};a.point[2]={.2f,1.2f,.3f};a.oriented=b.oriented=oriented;
  Basis r{{{std::cos(angle),0,std::sin(angle)},{0,1,0},{-std::sin(angle),0,std::cos(angle)}}};
  for(int i=0;i<3;++i){a.orientation[i]=IdentityBasis();b.orientation[i]={{{std::cos(angle),0,-std::sin(angle)},{0,1,0},{std::sin(angle),0,std::cos(angle)}}};b.point[i]=Add(Transform(r,a.point[i]),delta);}
  auto f=Fit(a,b);Check(f.error<.00001f,"known rigid transform fits positions");Check(std::fabs(Angle(f.yaw-angle))<.00001f,"fit recovers signed yaw");
  Check(Length(Sub(f.Apply({.4f,.7f,-.2f}),Add(Transform(r,{.4f,.7f,-.2f}),delta)))<.00001f,"fit transports arbitrary root correctly");
 }
 std::puts("PASS: rigid-fit translation, signed yaw, orientations and root transport");
}
