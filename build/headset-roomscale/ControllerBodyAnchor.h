#pragma once
#include "BodyFollower.h"
#include "RoomscaleMotion.h"

namespace tr::firstperson {
// Adapter between one tracking-space body estimate and the existing rendering,
// collision and calibration interfaces. No movement classifiers live here.
struct ControllerBodyAnchor {
    struct Heading {bool active=false;float target=0;} heading;
    roomscale::Estimator motion;
    bool valid=false,held=false,rotating=false,translating=false;
    uint64_t serial=0;double time=0;
    float base=0,yaw=0,height=0,positionYaw=0,turnOutput=0;
    int reason=0;float handTravel[2]{};
    Vec head{},offset{},visualHead{},visualOffset{},visualCorrection{},renderHead{},renderOffset{};
    Vec previousHands[2]{};
    void Reset(){*this={};}
    float TrackingYaw(const BodyFollower& follower,double now,float headYaw) const {
        if(follower.valid && now>=follower.time && now-follower.time<=.25)
            return BodyAngle(follower.yaw-follower.base);
        return valid?motion.facing:headYaw;
    }
    Vec MeshOffset(Vec modelEye,float bodyYaw) const {
        return Sub(offset,Sub(YawVector(modelEye,bodyYaw),YawVector(modelEye,positionYaw)));
    }
    void Update(uint64_t frame,double now,Vec eye,Vec left,Vec right,float artificial,float bodyYaw,
                bool tracked,bool walking,float headYaw=0,float neckMetres=.15f,Vec forward={},
                float physicalHeightDrop=0,bool allowBodyTurn=true,float orientationYaw=NAN,
                const Basis* orientations=nullptr) {
        if(!tracked || !Finite({IdentityBasis(),eye}) || !Finite({IdentityBasis(),left}) ||
           !Finite({IdentityBasis(),right}) || !Finite({IdentityBasis(),forward}) ||
           !std::isfinite(now+artificial+bodyYaw+headYaw+neckMetres)) {Reset();return;}
        if(valid && serial==frame && base==artificial)return;
        if(Length(forward)<.1f)forward=YawVector({0,0,1},headYaw);
        roomscale::Pose pose;pose.eye=eye;pose.point[0]=Sub(eye,Scale(forward,std::clamp(neckMetres,0.f,.4f)));
        pose.point[1]=left;pose.point[2]=right;pose.time=now;
        pose.headYaw=std::isfinite(orientationYaw)?orientationYaw:headYaw;
        if(orientations){
            pose.oriented=true;
            for(int i=0;i<3;++i){
                if(!Finite({orientations[i],{}})){Reset();return;}
                pose.orientation[i]=orientations[i];
            }
        }
        const bool artificialTurn=valid && std::fabs(BodyAngle(artificial-base))>1.e-6f;
        if(!valid || now<time || now-time>.5 || artificialTurn) {
            const bool carry=artificialTurn && now>=time && now-time<=.5;
            const Vec carried=carry?offset:Vec{};
            const float initialYaw=carry?positionYaw:bodyYaw;
            Reset();valid=true;held=true;positionYaw=initialYaw;height=eye.y;
            head=Sub(eye,carried);offset=carried;motion.Capture(pose,head,bodyYaw);
            reason=artificialTurn?4:0;
        } else if(walking) {
            const float dt=float(std::clamp(now-time,0.,.05)),distance=Length(offset);
            if(distance>0)offset=Scale(offset,std::max(0.f,1-dt/distance));
            head=Sub(eye,offset);motion.Capture(pose,head,bodyYaw);
            held=false;translating=false;rotating=false;reason=3;
        } else {
            const Vec before=head;const float previousFacing=motion.facing;
            motion.Update(pose);
            if(!allowBodyTurn)motion.facing=previousFacing;
            // Confirmed acquisition can recover several earlier centimetres. Apply
            // that catch-up at a bounded speed rather than popping the mesh.
            const Vec correction=Flat(Sub(motion.position,head));
            const float distance=Length(correction),limit=2.f*float(std::clamp(now-time,0.,.025));
            if(distance>0)head=Add(head,Scale(correction,std::min(1.f,limit/distance)));
            offset=Flat(Sub(eye,head));
            translating=Length(Flat(Sub(head,before)))>1.e-6f;
            held=!translating;
            rotating=allowBodyTurn && ((motion.haveTurnOrigin && motion.mode==roomscale::Mode::Turn) ||
                std::fabs(BodyAngle(motion.facing-bodyYaw))>.008726646f);
            reason=translating?1:rotating?2:0;
        }
        serial=frame;time=now;base=artificial;yaw=motion.facing;
        heading.active=allowBodyTurn;heading.target=motion.facing;
        handTravel[0]=Length(Flat(Sub(left,previousHands[0])));
        handTravel[1]=Length(Flat(Sub(right,previousHands[1])));
        previousHands[0]=left;previousHands[1]=right;
        visualHead=renderHead=head;visualOffset=renderOffset=offset;visualCorrection={};
    }
};
}
