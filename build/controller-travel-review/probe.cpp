#include "ControllerTravel.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace tr::firstperson;
int main(int argc,char** argv) {
    for(int i=1;i<argc;++i) {
        FILE* f=nullptr;fopen_s(&f,argv[i],"r");if(!f)return 2;
        ControllerTravel travel;char line[4096];int n=0,active=0,bucket=-1,hits=0;Vec total{};
        while(fgets(line,sizeof(line),f)) {
            if(!strncmp(line,"body-input-reset",16)){travel={};continue;}
            if(strncmp(line,"body-input: ",12))continue;
            unsigned long long frame;double time;float base,body,yaw,neck;int tracked,walking;Vec eye,left,right,forward;
            if(sscanf(line+12,"%llu %lf %f %f %d %d %f %f %f %f %f %f %f %f %f %f %f %f %f %f",&frame,&time,&base,&body,&tracked,&walking,&yaw,&neck,&eye.x,&eye.y,&eye.z,&left.x,&left.y,&left.z,&right.x,&right.y,&right.z,&forward.x,&forward.y,&forward.z)!=20)return 3;
            Vec delta=travel.Update(Sub(eye,Scale(Flat(forward),neck)),left,right,time,walking!=0);
            if(int(frame/200)!=bucket) {if(hits)printf("%d: %d travel %.3f %.3f\n",bucket*200,hits,total.x,total.z);bucket=int(frame/200);hits=0;total={};}
            ++n;if(travel.active){++active;++hits; printf("ACCEPT %llu %.6f\n",frame,time);}total=Add(total,delta);
        }
        fclose(f);printf("%s: %d / %d accepted\n",argv[i],active,n);
    }
}
