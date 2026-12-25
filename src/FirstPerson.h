// FirstPerson.h -- first-person camera and controls for Tomb Raider IV/V.
#pragma once

namespace tr {
// A deliberate left-controller swing releases a held flare. No button binding.
void FirstPersonFlareMotion(bool allowed);
}
#include <cstdint>
#include "MotionGunMath.h"

namespace tr {
void FirstPersonUpdate();
// Force Modern Controls while FP is active; restore the entry mode on exit.
void FirstPersonControlModeUpdate();
void FirstPersonToggle();
void FirstPersonRecenter(bool measureHeight=false);
// Measure standing height/body size again once Lara stands still with the
// player's head level (System button, stale height). Logs the reason.
void FirstPersonRequestStandingCalibration(const char* why);
// Runtime System recenter changed the tracking basis; preserve world heading.
void FirstPersonTrackingOriginChanged(float yawCorrection);
void FirstPersonShutdown();
bool FirstPersonActive();
// Tracked grip position in world units (0 left, 1 right), first person only.
bool FirstPersonTrackedHandWorld(int hand,float out[3]);
bool FirstPersonPhysicalCrouch(bool allowed);
// True while a real jump should hold Jump (first person, Lara able to jump).
bool FirstPersonPhysicalJump(bool allowed);
// Consume Right Grip only while a nearby physical wall lever is grabbed.
bool FirstPersonSwitchGrip(bool down, bool allowed);
// Bit 0/1 consume left/right Grip only during a physical holster transfer.
unsigned FirstPersonHolsterGrips(bool left,bool right,bool leftValid,bool rightValid,bool allowed);
// True only while the native light camera draws its shadow map.
bool FirstPersonShadowPass();
// TR4's native reflection draw uses an intact native pose, not the live VR body.
bool FirstPersonNativeMirrorDrawing();
// Raised joint, depressed joint and brightness; zero outside the touched keypad draw.
bool FirstPersonKeypadLight(float out[4]);
// Wet sheen per HD palette slot (36) while Lara's own body draws.
bool FirstPersonWetSkin(float out[36]);
// Unmasked palette only within Lara's first-person body draw.
const float* FirstPersonBodyPalette(uint64_t& mask,int& count);
// Complete eye-view palette, including unarmed IK; physics uses the native capture above.
const float* FirstPersonRenderBodyPalette(uint64_t& mask,int& count);
// Hidden wrist palette slots whose mixed costume/forearm surfaces remain visible.
bool FirstPersonBodyClearance(float out[4],uint64_t& mask);
bool FirstPersonTorsoMeasureInfo(float inverse[12],uint64_t& mask,bool& measured);
bool FirstPersonTorsoBufferKnown(unsigned buffer);
void FirstPersonTorsoMeasure(unsigned buffer,const float low[3],const float high[3],unsigned vertices);
uint64_t FirstPersonBodyWristSeamMask();
// Render-scoped rigid floating-hand palette and anatomical cap centre.
const float* FirstPersonSealedHandSkin(int& joint,float centre[3]);
// Render-only HK optic pose; no native zoom, weapon or camera state mutations.
bool FirstPersonHKScopePose(motiongun::Frame& lens, motiongun::Frame& camera,float* radiusMetres=nullptr);
bool FirstPersonDrawingTrackedHands();
// Lara (body, hair) or the tracked arms is being drawn: water and parallax
// effects keep off her.
bool FirstPersonDrawingTrackedArms();
bool FirstPersonDrawingLara();
// Right-hand shotgun draw: model-space pump-slide offset (xyz) and
// yellow "pump first" flash strength 0..1 (w). False otherwise.
bool FirstPersonShotgunSlide(float offset[4]);
// Palette index only while a successfully corrected tracked-hand draw is active.
int FirstPersonTrackedHandJoint();
bool FirstPersonHKScopeAiming();
// Current equipped laser weapon, from tracked muzzle in FP or native wrist in TP.
bool WeaponLaserAim(motiongun::Vec& muzzle,motiongun::Vec& direction,int16_t& room);
bool FirstPersonCalibrationKeyReserved(int virtualKey);
// Called after view/graphics chords and physical-pad merge. Returns Y ownership.
bool FirstPersonGunTriggers(uint8_t& left, uint8_t& right, bool chordConsumed, bool y=false);
void FirstPersonInput(float& leftX, float& leftY, float& rightX, bool shifted,
                      bool jumpPressed = false, bool walkPressed = false);
} // namespace tr
