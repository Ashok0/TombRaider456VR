#pragma once
#include "BodyFollower.h"

namespace tr::firstperson {
// Tracking-space adapter. Horizontal HMD displacement belongs to roomscale;
// controllers pose hands and never classify or veto movement. Inspired by
// REFramework FirstPerson::update_player_roomscale / update_player_body_rotation
// (22c713cef9372b918c08d3c0550fcec0ea6714e4), implemented for TR's existing sweep.
// The legacy name is retained for rendering/calibration call-site compatibility.
struct ControllerBodyAnchor {
    struct Heading {bool active=false;float target=0;} heading;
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
        return valid?yaw:headYaw;
    }
    Vec MeshOffset(Vec modelEye,float bodyYaw) const {
        // Changing facing alone must not orbit the mesh around the calibrated
        // model-eye offset. Translation still follows the HMD exactly once.
        return Sub(offset,Sub(YawVector(modelEye,bodyYaw),YawVector(modelEye,positionYaw)));
    }
    void Update(uint64_t frame,double now,Vec eye,Vec left,Vec right,float artificial,float bodyYaw,
                bool tracked,bool walking,float headYaw=0,float neckMetres=.15f,Vec forward={},
                float physicalHeightDrop=0,bool allowBodyTurn=true,float orientationYaw=NAN,
                const Basis* orientations=nullptr) {
        if(!tracked || !Finite({IdentityBasis(),eye}) ||
           !std::isfinite(now+artificial+bodyYaw+headYaw)) {Reset();return;}
        if(valid && serial==frame && base==artificial)return;
        const bool fresh=!valid || now<time || now-time>.5;
        const Vec before=head;
        if(fresh) {
            Reset();valid=true;positionYaw=bodyYaw;height=eye.y;
        }
        // Never rewrite vertical tracking/calibration, or accumulate deltas
        // across a reset. The VR origin and collision consumer own rebasing.
        head={eye.x,height,eye.z};offset={};
        translating=!fresh && Length(Flat(Sub(head,before)))>1.e-6f;
        held=!translating;
        yaw=allowBodyTurn ? BodyAngle(std::isfinite(orientationYaw)?orientationYaw:headYaw) : bodyYaw;
        rotating=allowBodyTurn && std::fabs(BodyAngle(yaw-bodyYaw))>1.e-6f;
        heading.active=allowBodyTurn;heading.target=yaw;
        reason=walking?3:translating?1:rotating?2:0;
        serial=frame;time=now;base=artificial;
        const Vec hands[2]={left,right};
        for(int i=0;i<2;++i) {
            handTravel[i]=Finite({IdentityBasis(),hands[i]}) ? Length(Flat(Sub(hands[i],previousHands[i]))) : 0;
            previousHands[i]=Finite({IdentityBasis(),hands[i]}) ? hands[i] : Vec{};
        }
        visualHead=renderHead=head;visualOffset=renderOffset=offset;visualCorrection={};
    }
};
}
