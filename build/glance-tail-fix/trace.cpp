#include "ControllerBodyAnchor.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace tr::firstperson;
int main(int argc,char** argv) {
    FILE* f=nullptr;fopen_s(&f,argv[1],"r");if(!f)return 2;
    ControllerBodyAnchor anchor;char line[4096];int accepted=0,newSteps=0;float maxTurnShift=0;
    while(fgets(line,sizeof(line),f)) {
        if(!strncmp(line,"body-input-reset",16)){anchor.Reset();continue;}
        if(strncmp(line,"body-input: ",12))continue;
        unsigned long long frame;double time;float base,body,yaw,neck;int tracked,walking;Vec eye,left,right,forward;
        if(sscanf(line+12,"%llu %lf %f %f %d %d %f %f %f %f %f %f %f %f %f %f %f %f %f %f",&frame,&time,&base,&body,&tracked,&walking,&yaw,&neck,&eye.x,&eye.y,&eye.z,&left.x,&left.y,&left.z,&right.x,&right.y,&right.z,&forward.x,&forward.y,&forward.z)!=20)return 3;
        const char* drop=strstr(line," drop="),*orientation=strstr(line," orientation-yaw=");
        const Vec old=anchor.head;const bool valid=anchor.valid;
        anchor.Update(frame,time,eye,left,right,base,body,tracked,walking,yaw,neck,forward,drop?float(atof(drop+6)):0,true,orientation?float(atof(orientation+17)):NAN);
        accepted+=anchor.translating;
#ifndef BASELINE
        newSteps+=anchor.sharedTravel.active;
#endif
        if(valid && !walking && !anchor.translating)maxTurnShift=std::max(maxTurnShift,Length(Flat(Sub(anchor.head,old))));
        if(frame>=4700 && (Length(Flat(Sub(anchor.head,old)))>.00001f || frame%60==0)) printf("%llu %.4f %.4f %.4f %.4f %d %d\n",frame,eye.x,eye.z,anchor.head.x,anchor.head.z,anchor.translating,anchor.rotating);
        if(frame>=4700 && Length(Flat(Sub(anchor.head,old)))>.00001f)printf("PATH %llu legacy=%d shared=%d yaw=%.3f tilt=%.3f inspection=%d/%d gap=%.3f\n",frame,anchor.diagnosticLegacy,anchor.diagnosticShared,orientation?float(atof(orientation+17)):yaw,std::atan2(right.y-left.y,Length(Flat(Sub(right,left)))),anchor.inspectionHold,anchor.loweredInspectionHold,eye.y-(left.y+right.y)*.5f);
    }
    printf("accepted %d shared %d maximum nonwalking shift %.6f\n",accepted,newSteps,maxTurnShift);
}
