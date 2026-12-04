#pragma once
#include "BodyFollower.h"
#include "PlantedPivotEvidence.h"
#include "InspectionStepEvidence.h"
#include "InspectionTurnEvidence.h"
#include "CoherentBodyMotion.h"
#include "InspectionTravelEvidence.h"
#include "ControllerTravel.h"
#include "TrackedInspectionMotion.h"
#include "TrackedTurnTravelGuard.h"
namespace tr::firstperson {
// Controller POSITIONS, not their aim. Require coordinated head/hand travel.
// A fixed reference and separate entry/continuation thresholds reject noise without
// mistaking a slow cumulative physical step for stationary hands.
// A physical step needs repeated directional agreement, not one frame where
// headset sway happens to coincide with controller noise. This state is separate
// from facing and keeps its own observation references across detector resets.
struct PhysicalStepIntent {
    bool valid=false,moving=false;int samples=0;
    Vec neck{},hands[2]{},direction{};
    double began=0,last=0;
    void Capture(Vec eye,Vec left,Vec right,double now) {
        valid=true;moving=false;samples=0;neck=eye;hands[0]=left;hands[1]=right;
        direction={};began=last=now;
    }
    bool Observe(Vec eye,Vec left,Vec right,double now,bool coherent) {
        if(!valid || now<last || now-last>.12) Capture(eye,left,right,now);
        const Vec travel=Flat(Sub(eye,neck));const float distance=Length(travel);
        if(coherent && distance>=.006f &&
           Length(Flat(Sub(left,hands[0])))>=.001f && Length(Flat(Sub(right,hands[1])))>=.001f) {
            const Vec next=Scale(travel,1/distance);
            if(samples==0 || Dot(next,direction)<.85f) {samples=1;began=now;moving=false;}
            else ++samples;
            direction=next;neck=eye;hands[0]=left;hands[1]=right;last=now;
            if(samples>=2 && now-began>=.04) moving=true;
        }
        return moving;
    }
};
struct ControllerBodyAnchor {
    RoomscaleHeadingRecovery heading,inspectionHeading;
    bool observingInspectionTurn=false,inspectionHeadLed=false;
    double inspectionQuietSince=0;float inspectionQuietYaw=0;
    CoherentBodyMotion coherentMotion;
    PhysicalStepIntent stepIntent;
    ControllerTravel sharedTravel;
    TrackedInspectionMotion trackedInspection;
    TrackedTurnTravelGuard turnTravelGuard;
    float positionYaw=0;
    InspectionTravelEvidence inspectionTravel;
    PlantedPivotEvidence pivotEvidence,inspectionEvidence;
    InspectionStepEvidence inspectionStep;
    InspectionTurnEvidence inspectionTurn;
    OpposedStanceRecovery opposedRecovery;
    float turnOutput=0; // Facing is supplied exclusively as an absolute target.
    bool valid=false,held=false,rotating=false,translating=false;
    bool inspectionHold=false;
    bool loweredInspectionHold=false;
    bool inspectionTurnActive=false;
    double lastInspectionStep=-INFINITY;
    uint64_t serial=0;
    double time=0,moved=0,referenceTime=0,translated=0;
    float base=0,yaw=0,height=0,motionYaw=0;
    int reason=0;float handTravel[2]{};
    Vec visualHead{},visualOffset{},visualCorrection{};
    // Final horizontal mesh placement is separate from the posture solver's
    // established anchor. Cosmetic turn centering must not change hip height.
    Vec renderHead{},renderOffset{};
    Vec hands[2]{},sampleHands[2]{},sampleEye{},offset{},head{},motionEye{},motionRawEye{},consumedTravel{};
    float sampleHeadYaw=0,sampleGazeYaw=0,motionOrientationYaw=0;
    Vec neutralEyeOffset{},sampleNeckOffset{},motionPivot{};float motionGazeYaw=0;
    Vec motionSampleHands[2]{};double handMotionTime=0;
    // The model eye-to-root offset rotates; the physical body centre does
    // not. Resolve this at draw time using the follower's CURRENT yaw, after
    // its angular update, rather than caching last frame's render correction.
    Vec MeshOffset(Vec modelEye,float bodyYaw) const {
        const Vec correction=Sub(YawVector(modelEye,bodyYaw),YawVector(modelEye,positionYaw));
        return Sub(offset,correction);
    }
    void Reset() { *this={}; }
    float TrackingYaw(const BodyFollower& follower,double now,float headYaw) const {
        // Crouched weapon passes can draw only the hands, leaving the body
        // follower valid but unsampled. Its old yaw must not overwrite turns
        // accepted while the mesh is hidden. Match the follower's own expiry.
        if(follower.valid && now>=follower.time && now-follower.time<=.25)
            return BodyAngle(follower.yaw-follower.base);
        return valid ? (heading.active ? heading.target : yaw) : headYaw;
    }
    void Update(uint64_t frame,double now,Vec eye,Vec left,Vec right,float artificial,float bodyYaw,bool tracked,bool walking,float headYaw=0,float neckMetres=.15f,Vec headForward={},float physicalHeightDrop=0,bool allowBodyTurn=true,float headOrientationYaw=NAN,const Basis* orientations=nullptr) {
        if(!tracked || !Finite({IdentityBasis(),eye}) || !Finite({IdentityBasis(),left}) ||
           !Finite({IdentityBasis(),right}) || !Finite({IdentityBasis(),headForward}) || !std::isfinite(now+artificial+bodyYaw+headYaw+neckMetres)) {Reset();return;}
        // The forward eye-to-neck offset shrinks horizontally when looking
        // down. Normalizing its XZ projection invents lateral neck travel in
        // a downward glance. Preserve the tracked forward vector's pitch;
        // zero supplies the legacy level-head model for yaw-only callers.
        const Vec neckOffset=Scale(Length(headForward)>.1f ? Flat(headForward) :
            YawVector({0,0,1},headYaw),std::clamp(neckMetres,0.f,.4f));
        const Vec walkEye=Sub(eye,neckOffset);
        // Locomotion yaw freezes near vertical to avoid turning the camera.
        // Planted-glance evidence still needs the raw gaze direction. Keep
        // separate references so returning to walking never mixes the two.
        const float gazeYaw=std::hypot(headForward.x,headForward.z)>.05f ? std::atan2(headForward.x,headForward.z) : headYaw;
        const float orientationYaw=std::isfinite(headOrientationYaw) ? headOrientationYaw : gazeYaw;
        const bool raisedHands=left.y>eye.y-.5f && right.y>eye.y-.5f;
        if(valid && serial==frame && artificial==base) return;
        const bool turn=valid && std::fabs(BodyAngle(artificial-base))>1.e-6f;
        if(!valid || now<time || now-time>.5 || turn) {
            // This correction is the body-to-eye separation in tracking space.
            // Keep it in that basis so artificial yaw carries the body with the
            // eye. Counter-rotating it pins the correction in world space and
            // makes the mesh drift sideways until each full revolution.
            // Only VRSystem's pending eye translation is counter-rotated.
            const bool carryVisual=turn && now>=time && now-time<=.5;
            const Vec carriedOffset=carryVisual ? offset : Vec{};
            const float carriedYaw=positionYaw;
            const Vec calibratedEyeOffset=neutralEyeOffset;
            *this={};valid=true;held=true;serial=frame;time=moved=referenceTime=now;base=artificial;
            // Recentring while looking down makes calibrated height drop zero.
            // That is not evidence that an inspection ended or feet moved.
            loweredInspectionHold=headForward.y<-.85f;
            motionSampleHands[0]=sampleHands[0]=hands[0]=left;
            motionSampleHands[1]=sampleHands[1]=hands[1]=right;handMotionTime=now;
            positionYaw=carryVisual ? carriedYaw : bodyYaw;
            neutralEyeOffset=YawVector(neckOffset,-bodyYaw);
            visualHead=head=eye;motionEye=walkEye;motionRawEye=eye;motionYaw=headYaw;motionGazeYaw=gazeYaw;motionOrientationYaw=orientationYaw;
            if(carryVisual) {
                offset=visualOffset=carriedOffset;head=visualHead=Sub(eye,visualOffset);
                visualCorrection=Sub(visualHead,head);neutralEyeOffset=calibratedEyeOffset;
            }
            renderOffset=offset;renderHead=head;
            motionPivot=Sub(head,YawVector({0,0,std::clamp(neckMetres,0.f,.4f)},bodyYaw));yaw=bodyYaw;height=eye.y;reason=turn ? 4 : 0;
            stepIntent.Capture(walkEye,left,right,now);
            sampleEye=eye;sampleHeadYaw=headYaw;sampleGazeYaw=gazeYaw;sampleNeckOffset=neckOffset;
            sharedTravel.Update(walkEye,left,right,now,walking,head,std::isfinite(headOrientationYaw) ? headOrientationYaw : headYaw);
            trackedInspection.Update(eye,left,right,orientations,now);
            turnTravelGuard.Update(eye,left,right,orientationYaw,now,walking);
            heading.Update(eye,left,right,bodyYaw,headYaw,now,head);return;
        }
        const bool observedTurn=turnTravelGuard.Update(eye,left,right,orientationYaw,now,walking);
        const Vec slowPair=Flat(Sub(right,left));
        const float slowFacing=heading.valid ? BodyAngle(heading.bodyOrigin+std::atan2(slowPair.x,slowPair.z)-heading.facingOrigin) : bodyYaw;
        if(walking) coherentMotion.Reset();
        const bool slowMotion=!walking && Length(headForward)>.1f && coherentMotion.Update(eye,left,right,headYaw,now,allowBodyTurn && headForward.y>-.90f,std::fabs(BodyAngle(headYaw-slowFacing))<.104719755f);
        const bool slowTurn=slowMotion && coherentMotion.turn,slowStep=slowMotion && coherentMotion.step;
        const bool sustainedTravel=inspectionTravel.Update(walkEye,left,right,now,
            std::isfinite(headOrientationYaw) ? headOrientationYaw : gazeYaw);
        const bool trackedInspectionTilt=trackedInspection.Update(eye,left,right,orientations,now);
        // Evidence may span several frames, but a new head pose cannot spend
        // old controller travel after both controllers have stopped.
        const bool freshHands=Length(Flat(Sub(left,sampleHands[0])))>1.e-6f ||
            Length(Flat(Sub(right,sampleHands[1])))>1.e-6f;
        const Vec previousPair=Flat(Sub(sampleHands[1],sampleHands[0])),currentPair=Flat(Sub(right,left));
        const float handMotion[2]={Length(Flat(Sub(left,sampleHands[0]))),Length(Flat(Sub(right,sampleHands[1])))};
        const float currentHandTravel=std::max(handMotion[0],handMotion[1]);
        const float currentHeadTravel=Length(Flat(Sub(eye,sampleEye)));
        const float signedHeadTurn=BodyAngle(raisedHands && held && !heading.turning ? gazeYaw-sampleGazeYaw : headYaw-sampleHeadYaw);
        const float currentHeadTurn=std::fabs(signedHeadTurn);
        const float signedHandTurn=Length(previousPair)>.05f && Length(currentPair)>.05f ?
            BodyAngle(std::atan2(currentPair.x,currentPair.z)-std::atan2(previousPair.x,previousPair.z)) : 0;
        const float currentHandTurn=std::fabs(signedHandTurn);
        // A head-only pose cannot borrow controller movement from an earlier
        // step. Compare current movement before consulting longer windows.
        const bool headOnlyTravel=currentHeadTravel>std::max(.0015f,currentHandTravel*2.f);
        const Vec previousNeck=Sub(sampleEye,sampleNeckOffset);
        const Vec neckStep=Flat(Sub(walkEye,previousNeck));const float neckDistance=Length(neckStep);
        const Vec handStep[2]={Flat(Sub(left,sampleHands[0])),Flat(Sub(right,sampleHands[1]))};
        const bool currentStep=neckDistance>.0001f &&
            Dot(handStep[0],neckStep)>.95f*Length(handStep[0])*neckDistance &&
            Dot(handStep[1],neckStep)>.95f*Length(handStep[1])*neckDistance &&
            Length(Sub(handStep[0],neckStep))<std::max(.0005f,neckDistance*.35f) &&
            Length(Sub(handStep[1],neckStep))<std::max(.0005f,neckDistance*.35f);
        sampleEye=eye;sampleHeadYaw=headYaw;sampleGazeYaw=gazeYaw;sampleNeckOffset=neckOffset;
        sampleHands[0]=left;sampleHands[1]=right;
        // Millimetre tracking noise cannot sustain movement confidence;
        // cumulative controller travel renews the observation.
        if(Length(Flat(Sub(left,motionSampleHands[0])))>.006f ||
           Length(Flat(Sub(right,motionSampleHands[1])))>.006f) {
            motionSampleHands[0]=left;motionSampleHands[1]=right;handMotionTime=now;
        }
        const bool quietHands=now-handMotionTime>=.10 && !slowMotion;
        const float dt=float(std::clamp(now-time,0.,.05));serial=frame;time=now;turnOutput=0;
        if(walking) heading={};
        // A downward head-led inspection can eventually carry both hands
        // far enough to satisfy ordinary turn entry. Do not retroactively
        // convert that glance into a turn when the hands catch up. Keep this
        // separate from position/step evidence so physical walking still works.
        const Vec facingPair=Flat(Sub(right,left));
        const float controllerFacingBefore=heading.valid && Length(facingPair)>.05f ?
            BodyAngle(heading.bodyOrigin+std::atan2(facingPair.x,facingPair.z)-heading.facingOrigin) : bodyYaw;
        const bool wasInspection=inspectionHold || loweredInspectionHold;
        if(wasInspection && trackedInspectionTilt) {
            // A new step must start with observations after the planted
            // rocking motion. Its quieter tail cannot reuse the same travel
            // window to release the inspection on the first non-tilting pose.
            inspectionStep={};inspectionTravel={};sharedTravel={};
            coherentMotion.DiscardStepEvidence(now);
            stepIntent.Capture(walkEye,left,right,now);
        }
        const bool inspectionArc=inspectionEvidence.Update(eye,left,right,headForward,now,-.55f);
        // Holding the displayed stance must not erase evidence of a NEW turn.
        // Observe bilateral controller POSITION changes in a separate window,
        // with the normal rigid-triangle/head agreement checks. Deep near-
        // vertical inspections retain their existing stricter recovery path.
        if(wasInspection && !walking && allowBodyTurn) {
            if(!observingInspectionTurn) {
                inspectionHeading={};inspectionHeadLed=now<coherentMotion.headLeadUntil;
                inspectionQuietSince=now;inspectionQuietYaw=headYaw;
            }
            observingInspectionTurn=true;
            inspectionHeading.Update(eye,left,right,bodyYaw,headYaw,now,head);
            if(std::fabs(BodyAngle(headYaw-inspectionQuietYaw))>.04f) {
                inspectionQuietYaw=headYaw;inspectionQuietSince=now;
            }
            if(now<coherentMotion.headLeadUntil || headForward.y<=-.90f) inspectionHeadLed=true;
            // Hands catching up with a head-led glance are still that gesture.
            // Require a settled head/controller pose before arming a new turn.
            if(inspectionHeadLed && headForward.y>-.90f && now>=coherentMotion.headLeadUntil &&
               now-inspectionHeading.quietSince>.20 && now-inspectionQuietSince>.20) {
                inspectionHeadLed=false;inspectionHeading={};
                inspectionHeading.Update(eye,left,right,bodyYaw,headYaw,now,head);
            }
        } else {inspectionHeading={};observingInspectionTurn=false;}
        const float freshHeadTurn=BodyAngle(headYaw-inspectionHeading.headReference);
        const float freshBodyTurn=BodyAngle(inspectionHeading.target-inspectionHeading.bodyOrigin);
        // This is an escape from an inspection, not the ordinary turn entry.
        // Require 20 degrees of fresh, matching head/controller progression;
        // deeper downward poses keep the existing orbit-based recovery.
        const bool freshInspectionTurn=observingInspectionTurn && headForward.y>-.85f &&
            !inspectionHeadLed && inspectionHeading.sampleAccepted &&
            now-inspectionHeading.referenceTime>=.25 && now>=coherentMotion.headLeadUntil &&
            std::fabs(BodyAngle(freshHeadTurn-freshBodyTurn))<.12f+.2f*std::fabs(freshHeadTurn) &&
            std::fabs(freshHeadTurn)>=.35f && std::fabs(freshBodyTurn)>=.35f;
        const bool wasRecovering=opposedRecovery.active;
        const bool recoveringOpposed=opposedRecovery.Update(now,bodyYaw,headYaw,controllerFacingBefore,
            Length(facingPair),eye,head,wasInspection,walking || !allowBodyTurn);
        if(wasRecovering && !recoveringOpposed) {
            // Replant at the displayed body after the accepted pose completes.
            // Unapplied inspection gestures cannot survive this handoff.
            heading={};
        }
        const bool inspectionOrbit=inspectionTurn.Update(eye,left,right,headForward,headYaw,now) && allowBodyTurn;
        const bool inspectionTurnConfirmed=inspectionOrbit || recoveringOpposed || slowTurn || freshInspectionTurn;
        if(inspectionTurnConfirmed) inspectionTurnActive=true;
        else if(!heading.turning) inspectionTurnActive=false;
        // Fresh ordinary turn evidence is also sufficient. Requiring the
        // inspection-specific entry path lets a downward gaze cancel a turn
        // already admitted by the normal controller classifier.
        const bool continuingPhysicalTurn=heading.turning && now<=heading.continuousUntil;
        const bool inspectionStepObserved=inspectionStep.Update(eye,left,right,
            std::isfinite(headOrientationYaw) ? headOrientationYaw : headYaw,now);
        if(!(wasInspection && trackedInspectionTilt) &&
           (slowStep || (inspectionStepObserved && (!wasInspection || sustainedTravel)))) lastInspectionStep=now;
        const bool releaseInspection=inspectionTurnConfirmed || continuingPhysicalTurn || walking || now-lastInspectionStep<2. || headForward.y>-.35f ||
            std::fabs(BodyAngle(gazeYaw-bodyYaw))<.174532925f;
        if(releaseInspection) inspectionHold=false;
        else if(inspectionArc && headForward.y<-.55f && !heading.turning &&
                std::fabs(BodyAngle(gazeYaw-controllerFacingBefore))>.34906585f)
            inspectionHold=true;
        const auto holdHeading=[&]() {
            // Freeze output without losing the stance's absolute controller
            // facing. Releasing a hold must include the turn already observed,
            // not restart yaw from the middle of a physical rotation.
            if(!heading.valid) heading.Update(eye,left,right,bodyYaw,headYaw,now,head);
            heading.Capture(eye,left,right,headYaw,now);
            heading.target=bodyYaw;heading.active=heading.established=false;
            heading.sampleAccepted=false;rotating=false;yaw=bodyYaw;
        };
        if(inspectionHold) holdHeading();
        // A deep inspection can rotate head AND hands coherently over planted
        // feet. Once the player is lowered and looking steeply down, a later
        // correlated sample must not promote the same inspection to a turn.
        // Use calibrated physical height (including the neck arc), not the
        // animated landing camera or a gaze-dependent posture compensation.
        if(inspectionTurnConfirmed || continuingPhysicalTurn || walking || now-lastInspectionStep<2. ||
           (headForward.y>-.35f && physicalHeightDrop<.05f) || !std::isfinite(physicalHeightDrop))
            loweredInspectionHold=false;
        else if(headForward.y<-.85f && physicalHeightDrop>.18f)
            loweredInspectionHold=true;
        // Looking up or taking a step ends an inspection without authorizing
        // its arm gestures as unconsumed yaw. Only a proven turn keeps that
        // earlier facing reference for recovery.
        if(wasInspection && !inspectionHold && !loweredInspectionHold &&
           !inspectionTurnConfirmed && !continuingPhysicalTurn) heading={};
        if(loweredInspectionHold) holdHeading();
        // Entry evidence must not revoke an established step or body turn.
        // Only fresh, independently corroborated inspection arcs hold a stance.
        const bool plantedPivot=pivotEvidence.Update(eye,left,right,headForward,now,-.65f,headYaw) && !inspectionTurnConfirmed && !walking && !heading.turning && !translating;
        const bool deepPlantedGlance=pivotEvidence.deepStanceOrbit && headForward.y<-.85f && physicalHeightDrop>.18f;
        const bool currentPlantedGlance=pivotEvidence.stanceOrbit || deepPlantedGlance;
        const bool endedPhysicalTurn=heading.turning && currentPlantedGlance && !walking && !translating &&
            !recoveringOpposed && (!inspectionOrbit || deepPlantedGlance) && !slowTurn &&
            std::fabs(BodyAngle(headYaw-bodyYaw))<.523599f;
        if(plantedPivot) {
            // Reject output, but retain the absolute stance reference. Early
            // physical-turn samples can resemble a lean; discarding their
            // origin loses those degrees even after the turn is confirmed.
            holdHeading();
            stepIntent.Capture(walkEye,left,right,now);translating=false;
        }
        // An independently confirmed orbit can end a head-led inspection too.
        // Transfer its observer before the standing transition discards the
        // held reference, retaining the controller turn already accumulated.
        if(freshInspectionTurn || (inspectionOrbit && observingInspectionTurn)) {
            heading=inspectionHeading;
            if(!heading.sampleAccepted) {
                // Orbit evidence already established intent; continue from
                // this observer's original facing without another entry delay.
                heading.Capture(eye,left,right,headYaw,now);
                heading.turning=true;heading.continuousUntil=now+.38;
                heading.Update(eye,left,right,bodyYaw,headYaw,now,head);
            }
        } else if(slowTurn || inspectionOrbit) {
            // Both classifiers already verify a sustained head/hand trajectory.
            // Enter continuation directly; starting another 7 cm acquisition
            // window here creates a second delay after releasing inspection.
            const bool wasTurning=heading.turning;
            heading.Update(eye,left,right,bodyYaw,headYaw,now,head);
            if(!wasTurning && !heading.turning) heading.Capture(eye,left,right,headYaw,now);
            if(!heading.sampleAccepted) heading.target=slowFacing;
            heading.active=heading.established=heading.turning=heading.sampleAccepted=true;
            heading.continuousUntil=now+.38;
        } else if(recoveringOpposed) {
            heading.target=opposedRecovery.target;
            heading.active=heading.established=heading.turning=heading.sampleAccepted=true;
            heading.continuousUntil=now+.38;
        } else heading.Update(eye,left,right,bodyYaw,headYaw,now,head);
        if(endedPhysicalTurn) {
            holdHeading();inspectionHold=true;
            inspectionTurn={};inspectionTurnActive=false;
        }
        rotating=heading.turning;
        if(heading.established || rotating) yaw=bodyYaw;
        // Walking owns an independent observation window. Remove the rigid
        // turn around the neck before comparing travel; curved walking does
        // not produce parallel raw controller displacements.
        const Vec beforePair=Flat(Sub(hands[1],hands[0])),afterPair=Flat(Sub(right,left));
        const float beforeSpan=Length(beforePair),afterSpan=Length(afterPair);
        const Vec headDelta=Flat(Sub(walkEye,motionEye));
        float h=Length(headDelta);const float headTurn=BodyAngle(raisedHands && held && !heading.turning ? gazeYaw-motionGazeYaw : headYaw-motionYaw);
        const float glanceTurn=raisedHands && held ? BodyAngle(gazeYaw-motionGazeYaw) : headTurn;
        // A planted torso can swivel over its stance without taking a step.
        // Test that motion around the held body pivot, not around the moving
        // neck. Established turns/walking retain their previous fit/transport.
        Vec stepDelta=headDelta;
        Vec delta[2]{},common{};float best=INFINITY;bool usePlantedPivot=false;
        auto candidate=[&](float angle) {
            if(std::fabs(angle)>.7f) return;
            const Vec pivot=usePlantedPivot ? motionPivot : motionEye;
            const Vec d[2]={Flat(Sub(left,Add(pivot,YawVector(Sub(hands[0],pivot),angle)))),
                            Flat(Sub(right,Add(pivot,YawVector(Sub(hands[1],pivot),angle))))};
            const Vec step=usePlantedPivot ? Flat(Sub(walkEye,Add(pivot,YawVector(Sub(motionEye,pivot),angle)))) : headDelta;
            const Vec shared=Scale(Add(d[0],d[1]),.5f);
            const float error=Length(Sub(shared,step));
            if(error<best) {best=error;common=shared;delta[0]=d[0];delta[1]=d[1];stepDelta=step;h=Length(step);}
        };
        // Fit body travel after removing rotation of the controller frame.
        // While head and body agree, alternate fits tolerate opposing arm
        // swing. A head-led glance must not choose a different fit merely
        // because an aiming arc happens to match the headset's side lean.
        // A gaze/body mismatch persists after the short movement window is
        // refreshed. A sideways glance must not become an ordinary step just
        // because its next few degrees are small.
        const float controllerFacing=heading.valid && afterSpan>.05f ?
            BodyAngle(heading.bodyOrigin+std::atan2(afterPair.x,afterPair.z)-heading.facingOrigin) : bodyYaw;
        bool headLeading=std::fabs(BodyAngle((raisedHands && held ? gazeYaw : headYaw)-controllerFacing))>.35f;
        usePlantedPivot=headLeading && raisedHands && held && !heading.turning;
        if(beforeSpan>.05f && afterSpan>.05f) {
            const float pairTurn=BodyAngle(std::atan2(afterPair.x,afterPair.z)-std::atan2(beforePair.x,beforePair.z));
            const bool headLedIncrement=std::fabs(glanceTurn)>.06f && std::fabs(pairTurn)<std::fabs(glanceTurn)*.5f;
            headLeading=headLeading || headLedIncrement;
            usePlantedPivot=headLeading && raisedHands && held && !heading.turning;
            if(headLeading || (!headLedIncrement && std::fabs(BodyAngle(pairTurn-headTurn))<.15f)) candidate(pairTurn);
            if(!headLeading && !headLedIncrement && std::fabs(BodyAngle(pairTurn-headTurn))<.08f) candidate(headTurn);
        }
        // Extended arms magnify tiny aiming angles into lateral hand travel.
        // During a glance, retain the observed controller rotation; neither
        // ignoring that rotation nor substituting head yaw can authorize a
        // step. Without a usable pair, retain the ordinary bilateral test.
        if(!headLeading || beforeSpan<=.05f || afterSpan<=.05f) candidate(0);
        const float c=Length(common);
        const float rawTravel[2]={Length(Flat(Sub(left,hands[0]))),Length(Flat(Sub(right,hands[1])))};
        handTravel[0]=rawTravel[0];handTravel[1]=rawTravel[1];
        const float threshold=held && !slowStep ? .025f : .003f;
        // Both real controllers must travel; removing a head rotation from
        // fixed hands is never sufficient evidence. Allow modest arm swing
        // around the common step, but reject large asymmetric gestures.
        const bool translationCoherent=slowStep || !plantedPivot && h>0 && c>0 &&
            (!headLeading || (Dot(delta[0],delta[1])>.95f*Length(delta[0])*Length(delta[1]) &&
                Length(Sub(delta[0],delta[1]))<std::max(.008f,c*.25f))) &&
            Dot(common,stepDelta)>.95f*c*h &&
            Length(Sub(common,stepDelta))<std::max(.012f,h*.25f) &&
            Length(Sub(delta[0],stepDelta))<std::max(headLeading ? .012f : .035f,h*(headLeading ? .25f : .5f)) &&
            Length(Sub(delta[1],stepDelta))<std::max(headLeading ? .012f : .035f,h*(headLeading ? .25f : .5f));
        // Only admission uses the stance-relative residual. Existing accepted
        // movement transport stays in neck coordinates to preserve turn/step
        // consumption and avoid double-counting pending angular progress.
        const bool stepConfirmed=slowStep || stepIntent.Observe(walkEye,left,right,now,
            freshHands && !quietHands && translationCoherent);
        if(!walking && !stepConfirmed && !held) {held=true;height=eye.y;yaw=bodyYaw;}
        const bool inspectionPlanted=(inspectionHold || loweredInspectionHold) && now-lastInspectionStep>=2.;
        const bool ambiguousPair=beforeSpan<.12f || afterSpan<.12f;
        // A downward head pose cannot veto shared translation that exceeds
        // the travel explainable by a near-head turn of the controller pair.
        // Use actual device rotations to exclude coordinated upper-body tilt;
        // position-only callers retain the conservative inspection admission.
        const float pairRotation=beforeSpan>.05f && afterSpan>.05f ?
            std::fabs(BodyAngle(std::atan2(afterPair.x,afterPair.z)-std::atan2(beforePair.x,beforePair.z))) : INFINITY;
        const bool downwardStep=orientations && !trackedInspectionTilt &&
            h>std::max(ControllerTravel::NearHeadTurnRadius*pairRotation,
                ControllerTravel::UpperBodyTurnRadius*std::fabs(BodyAngle(orientationYaw-motionOrientationYaw)))+threshold &&
            !ControllerTravel::PlantedArc({motionEye,hands[0],hands[1]},{walkEye,left,right},false);
        const bool legacyTranslation=(headForward.y>-.55f || sustainedTravel || translating || downwardStep) && !inspectionPlanted && (!ambiguousPair || now-lastInspectionStep<2.) && (!(headOnlyTravel || (currentHeadTurn>.025f && currentHeadTurn>currentHandTurn*2.2f)) || currentStep) && stepConfirmed && freshHands && !quietHands && translationCoherent && c>=threshold && h>=threshold &&
            rawTravel[0]>=threshold*.35f && rawTravel[1]>=threshold*.35f &&
            Length(Flat(Scale(Add(Sub(left,hands[0]),Sub(right,hands[1])),.5f)))>=std::max(threshold*.8f,h*.5f);
        const Vec commonTravel=sharedTravel.Update(walkEye,left,right,now,walking,head,std::isfinite(headOrientationYaw) ? headOrientationYaw : headYaw);
        // The neck projection can orbit a stationary HMD. A rigid controller
        // turn around the tracked head is rotation, regardless of that virtual
        // neck displacement or whether facing has acquired its target yet.
        const bool rigidTurn=ControllerTravel::TurnInPlace(motionRawEye,hands[0],hands[1],eye,left,right);
        // Shared travel is another way to confirm a step, not permission to
        // bypass an established planted inspection. Its existing independent
        // step evidence releases that hold when genuine walking starts.
        const bool translation=!rigidTurn && !observedTurn && (legacyTranslation || (!inspectionPlanted && sharedTravel.active)) &&
            Length(Flat(Sub(eye,motionRawEye)))>.000001f;
        if(translation && !walking) {
            // Only measured travel owns the collision/body position. Neither
            // accepted yaw nor a heading-recovery target can translate it.
            const Vec pending=Sub(headDelta,consumedTravel);
            Vec travel=sharedTravel.active ? commonTravel : pending;
            // Both observers can corroborate the same uninterrupted step.
            // Releasing the shorter observation window must not discard the
            // earlier shared travel retained by the fine-motion observer.
            if(sharedTravel.active && translationCoherent &&
               Length(pending)>Length(travel) && Dot(pending,travel)>0)
                travel=pending;
            head=Add(head,Flat(travel));
        }
        if(translation) {translating=true;translated=now;}
        else if(now-translated>=.12) translating=false;
        if(walking || translation) {held=false;moved=now;}
        else if(now-moved>=.12) held=true;
        if(walking) {
            const float length=Length(offset);
            if(length>0) offset=Scale(offset,std::max(0.f,1-dt/length));
            head=Sub(eye,offset);height=eye.y;yaw=bodyYaw;
        }
        offset=Flat(Sub(eye,head));
        sharedTravel.Commit(head,now);
        visualHead=renderHead=head;visualOffset=renderOffset=offset;visualCorrection={};
        reason=walking ? 3 : translation ? 1 : rotating ? 2 : 0;
        if(observedTurn) {
            // Discard the eye orbit rather than banking it for a later pose
            // where a shorter step observation no longer sees the rotation.
            sharedTravel={};stepIntent.Capture(walkEye,left,right,now);
        }
        if(translation || walking || observedTurn || !translationCoherent || (wasInspection && trackedInspectionTilt)) {
            hands[0]=left;hands[1]=right;motionEye=walkEye;motionRawEye=eye;motionYaw=headYaw;motionGazeYaw=gazeYaw;motionOrientationYaw=orientationYaw;
            motionPivot=Sub(head,YawVector({0,0,std::clamp(neckMetres,0.f,.4f)},bodyYaw));
            referenceTime=now;consumedTravel={};
        }
    }
};
}
