#pragma once
// Experimental replacement. Not part of either game build; replay acceptance
// must pass before production integration. See README.txt.
#include "FirstPersonBodyIK.h"
#include <array>
#include <cstdint>

namespace tr::firstperson::roomscale {
inline Vec Horizontal(Vec v) {return {v.x,0,v.z};}
inline float Angle(float a) {return std::remainder(a,6.28318530718f);}
struct Pose {
    Vec eye{},point[3]{};
    Basis orientation[3]{};
    bool oriented=false;
    float headYaw=0;
    double time=0;
};
struct RigidMotion {
    Basis rotation=IdentityBasis();Vec before{},after{};
    float error=0,angle=0,yaw=0;
    Vec Apply(Vec p) const {return Add(after,Transform(rotation,Sub(p,before)));}
};

// One least-squares rigid fit owns the motion evidence. Device positions and
// orientation axes contribute to the same covariance, rather than independent
// detectors subsequently overriding one another's decisions.
inline RigidMotion Fit(const Pose& a,const Pose& b) {
    RigidMotion result;
    for(int i=0;i<3;++i) {
        result.before=Add(result.before,Scale(a.point[i],1.f/3));
        result.after=Add(result.after,Scale(b.point[i],1.f/3));
    }
    double s[3][3]{};
    for(int device=0;device<3;++device) {
        const Vec av=Sub(a.point[device],result.before),bv=Sub(b.point[device],result.after);
        const float ap[]={av.x,av.y,av.z},bp[]={bv.x,bv.y,bv.z};
        for(int i=0;i<3;++i) for(int j=0;j<3;++j) s[i][j]+=ap[i]*bp[j];
        if(a.oriented && b.oriented) {
            // The head can look independently. The positional triangle is
            // authoritative; the axes only regularize otherwise weak fits.
            const double lever=device==0 ? .04 : .08;
            for(int i=0;i<3;++i) for(int j=0;j<3;++j) for(int k=0;k<3;++k)
                s[i][j]+=lever*lever*(i==2?-1:1)*(j==2?-1:1)*
                    a.orientation[device].r[i][k]*b.orientation[device].r[j][k];
        }
    }
    // Horn's symmetric quaternion matrix. Jacobi diagonalization avoids the
    // sign/eigenvalue ambiguity of an unshifted power iteration.
    const double trace=s[0][0]+s[1][1]+s[2][2];
    double n[4][4]={
        {trace,s[1][2]-s[2][1],s[2][0]-s[0][2],s[0][1]-s[1][0]},
        {s[1][2]-s[2][1],s[0][0]-s[1][1]-s[2][2],s[0][1]+s[1][0],s[2][0]+s[0][2]},
        {s[2][0]-s[0][2],s[0][1]+s[1][0],-s[0][0]+s[1][1]-s[2][2],s[1][2]+s[2][1]},
        {s[0][1]-s[1][0],s[2][0]+s[0][2],s[1][2]+s[2][1],-s[0][0]-s[1][1]+s[2][2]}};
    double v[4][4]{};for(int i=0;i<4;++i)v[i][i]=1;
    for(int iteration=0;iteration<32;++iteration) {
        int p=0,q=1;double maximum=0;
        for(int i=0;i<4;++i)for(int j=i+1;j<4;++j)
            if(std::fabs(n[i][j])>maximum){maximum=std::fabs(n[i][j]);p=i;q=j;}
        if(maximum<1.e-11)break;
        const double theta=(n[q][q]-n[p][p])/(2*n[p][q]);
        const double t=(theta>=0?1.:-1.)/(std::fabs(theta)+std::sqrt(1+theta*theta));
        const double c=1/std::sqrt(1+t*t),sn=t*c,off=n[p][q];
        n[p][p]-=t*off;n[q][q]+=t*off;n[p][q]=n[q][p]=0;
        for(int k=0;k<4;++k) {
            if(k!=p && k!=q) {
                const double ap=n[k][p],aq=n[k][q];
                n[k][p]=n[p][k]=c*ap-sn*aq;n[k][q]=n[q][k]=sn*ap+c*aq;
            }
            const double vp=v[k][p],vq=v[k][q];v[k][p]=c*vp-sn*vq;v[k][q]=sn*vp+c*vq;
        }
    }
    int largest=0;for(int i=1;i<4;++i)if(n[i][i]>n[largest][largest])largest=i;
    double w=v[0][largest],x=v[1][largest],y=v[2][largest],z=v[3][largest];
    if(w<0){w=-w;x=-x;y=-y;z=-z;}
    result.rotation={{{float(1-2*(y*y+z*z)),float(2*(x*y-z*w)),float(2*(x*z+y*w))},
                      {float(2*(x*y+z*w)),float(1-2*(x*x+z*z)),float(2*(y*z-x*w))},
                      {float(2*(x*z-y*w)),float(2*(y*z+x*w)),float(1-2*(x*x+y*y))}}};
    result.angle=float(2*std::atan2(std::sqrt(x*x+y*y+z*z),w));
    result.yaw=std::atan2(result.rotation.r[0][2]-result.rotation.r[2][0],
                          result.rotation.r[0][0]+result.rotation.r[2][2]);
    for(int i=0;i<3;++i){const Vec d=Sub(result.Apply(a.point[i]),b.point[i]);result.error+=Dot(d,d)/3;}
    result.error=std::sqrt(result.error);return result;
}

enum class Mode { Quiet, Glance, Turn, Step };
struct Evidence {
    Mode mode=Mode::Quiet;RigidMotion fit{};
    float linear=0,angularAllowance=0,travel=0;bool decisive=false;
};
inline Evidence Evaluate(const Pose& a,const Pose& b) {
    Evidence e;e.fit=Fit(a,b);
    float distances[3]{};
    for(int i=0;i<3;++i)distances[i]=Length(Horizontal(Sub(b.point[i],a.point[i])));
    e.travel=(distances[0]+distances[1]+distances[2])/3;
    const float rawHeadTravel=Length(Horizontal(Sub(b.eye,a.eye)));
    if(std::max(rawHeadTravel,e.travel)<.006f && std::fabs(e.fit.yaw)<.025f)return e;
    e.decisive=std::max(rawHeadTravel,distances[0])>.015f;
    const float tolerance=.008f+e.travel*.15f;
    if(e.fit.error>tolerance){e.mode=Mode::Glance;return e;}
    const Vec displacement=Scale(Add(Add(Sub(b.point[0],a.point[0]),Sub(b.point[1],a.point[1])),Sub(b.point[2],a.point[2])),1.f/3);
    e.linear=Length(Horizontal(displacement));
    e.angularAllowance=2*std::sin(e.fit.angle*.5f)*.60f;
    const float headTurn=Angle(b.headYaw-a.headYaw),turn=e.fit.yaw;
    const Vec midBefore=Scale(Add(a.point[1],a.point[2]),.5f),midAfter=Scale(Add(b.point[1],b.point[2]),.5f);
    const float handSweep=Length(Horizontal(Sub(midAfter,midBefore)));
    if(std::fabs(turn)>.035f && headTurn*turn>0 &&
       std::fabs(headTurn)>.7f*std::fabs(turn) && std::fabs(headTurn)<1.3f*std::fabs(turn) &&
       handSweep>rawHeadTravel*1.25f && distances[0]<2*std::sin(std::fabs(turn)*.5f)*.18f+.003f && std::fabs(turn)>e.fit.angle*.95f) {
        e.mode=Mode::Turn;e.decisive=true;return e;
    }
    float translationError=0;
    for(int i=0;i<3;++i)translationError=std::max(translationError,Length(Sub(Sub(b.point[i],a.point[i]),displacement)));
    const bool shared=translationError<.008f+e.linear*.35f;
    if(shared && e.linear>e.angularAllowance+.012f) {
        e.mode=Mode::Step;e.decisive=true;return e;
    }
    e.mode=Mode::Glance;return e;
}

struct Estimator {
    struct Sample {Pose pose{};Vec position{};float facing=0;};
    std::array<Sample,96> samples{};int count=0,next=0;
    bool valid=false,haveStepOrigin=false;Mode mode=Mode::Quiet;
    Vec position{};float facing=0;Pose previous{};Sample stepOrigin{};
    Evidence evidence{};
    void Reset(){*this={};}
    void Capture(const Pose& p,Vec anchor,float yaw) {
        Reset();valid=true;position=anchor;facing=yaw;previous=p;
        samples[0]={p,position,facing};count=1;next=1;
    }
    void Update(const Pose& p) {
        if(!valid)return;
        if(p.time<previous.time || p.time-previous.time>.5){Capture(p,position,facing);return;}
        Sample reference{};bool selected=false;evidence={};
        // Read the freshest informative interval first. An older turn cannot
        // overrule fresh evidence that the next gesture is a glance or step.
        for(double age:{.08,.16,.24,.40,.60}) {
            const Sample* found=nullptr;double error=1.e9;
            for(int k=0;k<count;++k) {
                const auto& s=samples[(next-count+k+96)%96];const double elapsed=p.time-s.pose.time;
                if(elapsed<.04 || elapsed>.65)continue;
                if(std::fabs(elapsed-age)<error){error=std::fabs(elapsed-age);found=&s;}
            }
            if(!found || error>.035)continue;
            const auto candidate=Evaluate(found->pose,p);
            if(candidate.decisive || candidate.mode==Mode::Step || candidate.mode==Mode::Turn) {
                reference=*found;evidence=candidate;selected=true;break;
            }
        }
        mode=selected?evidence.mode:Mode::Quiet;
        const float leftFresh=Length(Horizontal(Sub(p.point[1],previous.point[1])));
        const float rightFresh=Length(Horizontal(Sub(p.point[2],previous.point[2])));
        const bool freshHands=leftFresh>1.e-6f && rightFresh>1.e-6f;
        if(mode==Mode::Step && freshHands) {
            if(!haveStepOrigin){stepOrigin=reference;haveStepOrigin=true;}
            const auto motion=Fit(stepOrigin.pose,p);
            const Vec delta=Horizontal(Sub(motion.after,motion.before));
            position=Add(stepOrigin.position,delta);
        } else if(mode==Mode::Turn && freshHands) {
            haveStepOrigin=false;
            facing=Angle(reference.facing+evidence.fit.yaw);
        } else if(mode==Mode::Glance) haveStepOrigin=false;
        if(count==0 || p.time-samples[(next+95)%96].pose.time>=.008) {
            samples[next]={p,position,facing};next=(next+1)%96;count=std::min(96,count+1);
        }
        previous=p;
    }
};
}
