// Build with cl /std:c++17 /EHsc /Isrc tools/body_anchor_replay.cpp
// Usage: body_anchor_replay.exe path\to\TombRaiderVR.log
#include <cstdio>
#include "ControllerBodyAnchor.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>
int main(int argc,char** argv) {
    if(argc!=2) {std::fprintf(stderr,"Usage: body_anchor_replay.exe session.log\n");return 2;}
    FILE* file=nullptr;if(fopen_s(&file,argv[1],"r") || !file) return 2;
    tr::firstperson::ControllerBodyAnchor anchor;
    tr::firstperson::RoomscaleHeadingRecovery probe; bool probing=false; float probeHead=0,probeBody=0;
    char line[4096]{};int samples=0,errors=0,lineNumber=0;float worst=0;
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
        const bool hold=anchor.inspectionHold || anchor.loweredInspectionHold;
        if(hold && !probing) {probe={};probeHead=yaw;probeBody=body;if(frame>42000)std::printf("ENTER %llu headLead=%f\n",frame,anchor.coherentMotion.headLeadUntil-time);}
        probing=hold;
        if(hold) { probe.Update(eye,left,right,body,yaw,time,anchor.head);
            if(frame>42000 && probe.sampleAccepted && frame%10==0) std::printf("PROBE %llu head=%.1f body=%.1f change=%.1f target=%.1f\n",frame,yaw*57.29578f,body*57.29578f,tr::firstperson::BodyAngle(yaw-probeHead)*57.29578f,probe.target*57.29578f);
        }
        anchor.Update(frame,time,eye,left,right,base,body,tracked!=0,walking!=0,yaw,neck,forward,physicalDrop);
        if(frame>13000 && frame<13600 && frame%10==0) std::printf("STATE %llu %.3f body=%.1f head=%.1f pitch=%.2f drop=%.2f rot=%d hold=%d/%d lead=%d ttl=%.2f probe=%d/%d age=%.2f ht=%.1f bt=%.1f quiet=%.2f/%.2f span=%.2f\n",frame,time,
            body*57.29578f,yaw*57.29578f,forward.y,physicalDrop,anchor.rotating,anchor.inspectionHold,anchor.loweredInspectionHold,
            anchor.inspectionHeadLed,anchor.coherentMotion.headLeadUntil-time,anchor.inspectionHeading.sampleAccepted,anchor.inspectionHeading.turning,time-anchor.inspectionHeading.referenceTime,
            tr::firstperson::BodyAngle(yaw-anchor.inspectionHeading.headReference)*57.29578f,tr::firstperson::BodyAngle(anchor.inspectionHeading.target-anchor.inspectionHeading.bodyOrigin)*57.29578f,
            time-anchor.inspectionHeading.quietSince,time-anchor.inspectionQuietSince,tr::firstperson::Length(tr::firstperson::Flat(tr::motiongun::Sub(right,left))));
        if(frame>13000 && frame<13600 && frame%10==0) std::printf("MAIN %llu target=%.1f ref=%.1f origin=%.1f age=%.2f quiet=%.2f geo=%.2f count=%d yaw=%.1f\n",frame,anchor.heading.target*57.29578f,anchor.heading.headReference*57.29578f,anchor.heading.bodyOrigin*57.29578f,time-anchor.heading.referenceTime,time-anchor.heading.quietSince,anchor.heading.geometryRejectedSince<0?-1:time-anchor.heading.geometryRejectedSince,anchor.heading.coherentSamples,anchor.yaw*57.29578f);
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

