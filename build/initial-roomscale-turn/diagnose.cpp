#include <cstdio>
#define DIAG_TURN
// Build with cl /std:c++17 /EHsc /Isrc tools/body_anchor_replay.cpp
// Usage: body_anchor_replay.exe path\to\TombRaiderVR.log
#include "ControllerBodyAnchor.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>
using namespace tr::firstperson; using namespace tr::motiongun; int main(int argc,char** argv) {
    if(argc!=2) {std::fprintf(stderr,"Usage: body_anchor_replay.exe session.log\n");return 2;}
    FILE* file=nullptr;if(fopen_s(&file,argv[1],"r") || !file) return 2;
    tr::firstperson::ControllerBodyAnchor anchor;
    double printed=0;char line[4096]{};int samples=0,errors=0,lineNumber=0;float worst=0;
    while(std::fgets(line,sizeof(line),file)) {
        ++lineNumber;
        if(!std::strncmp(line,"body-input-reset",16)) {anchor.Reset();continue;}
        if(std::strncmp(line,"body-input: ",12)) continue;
        unsigned long long frame=0;double time=0;float base=0,body=0,yaw=0,neck=0,x=0,z=0;
        int tracked=0,walking=0,held=0,turn=0,move=0;
        tr::motiongun::Vec eye{},left{},right{},forward{};
        const int read=std::sscanf(line+12,
            "%llu %lf %f %f %d %d %f %f %f %f %f %f %f %f %f %f %f %f %f %f -> %f %f %d %d %d",
            &frame,&time,&base,&body,&tracked,&walking,&yaw,&neck,
            &eye.x,&eye.y,&eye.z,&left.x,&left.y,&left.z,&right.x,&right.y,&right.z,
            &forward.x,&forward.y,&forward.z,&x,&z,&held,&turn,&move);
        if(read!=25) {std::fprintf(stderr,"Incomplete input at line %d\n",lineNumber);++errors;continue;}
        const char* dropText=std::strstr(line," drop=");
        const float physicalDrop=dropText ? float(std::atof(dropText+6)) : 0.f;
        anchor.Update(frame,time,eye,left,right,base,body,tracked!=0,walking!=0,yaw,neck,forward,physicalDrop);
        if(lineNumber>=49426 && lineNumber<51200 && time-printed>.1) {
 printed=time; auto& h=anchor.heading;
 auto pair=Flat(Sub(right,left)),old=Flat(Sub(h.hands[1],h.hands[0]));
 float angle=BodyAngle(std::atan2(pair.x,pair.z)-std::atan2(old.x,old.z));
 auto pred=Add(Scale(Add(left,right),.5f),YawVector(Sub(h.eyeReference,Scale(Add(h.hands[0],h.hands[1]),.5f)),angle));
 printf("L%d t%.3f head%.1f body%.1f ref%.2f hand%.1f gaze%.1f travel%.0f/%.0f err%.0f coh%d turn%d slow%d lead%.2f hold%d/%d target%.1f\n",lineNumber,time,yaw*57.3f,body*57.3f,time-h.referenceTime,angle*57.3f,BodyAngle(yaw-h.headReference)*57.3f,Length(Flat(Sub(left,h.hands[0])))*1000,Length(Flat(Sub(right,h.hands[1])))*1000,Length(Flat(Sub(pred,eye)))*1000,h.coherentSamples,int(h.turning),int(anchor.coherentMotion.turn),anchor.coherentMotion.headLeadUntil-time,int(anchor.inspectionHold),int(anchor.loweredInspectionHold),h.target*57.3f);
 }
 const float error=std::hypot(anchor.head.x-x,anchor.head.z-z);worst=std::max(worst,error);++samples;
        if(error>.00001f || anchor.held!=(held!=0) || anchor.rotating!=(turn!=0) || anchor.translating!=(move!=0)) {
            if(errors<8) std::printf("Mismatch at line %d pose %llu: position %.4f mm, flags %d/%d/%d expected %d/%d/%d\n",
                lineNumber,frame,error*1000,int(anchor.held),int(anchor.rotating),int(anchor.translating),held,turn,move);
            ++errors;
        }
    }
    std::fclose(file);
    std::printf("Replayed %d poses; %d mismatches; maximum position error %.6f mm\n",samples,errors,worst*1000);
    return samples==0 ? 2 : errors ? 1 : 0;
}

