from pathlib import Path
import shutil
root=Path('build/tr123-nov27-port/work'); source=Path('src')
for name in ['BodyFollower.h','ControllerBodyAnchor.h','ControllerBodyAnchor.inl','FirstPersonBodyIK.h','FirstPersonClearance.h','FirstPersonStabilization.h','PhysicalHolster.h','TorsoClearance.h','FirstPerson.cpp']:
 shutil.copy2(Path('C:/dev/TombRaider123VR/src')/name,root/'src'/name)
shutil.copy2('C:/dev/TombRaider123VR/TombRaiderVR.vcxproj',root/'TombRaiderVR.vcxproj')
def read(n): return (root/'src'/n).read_text()
def write(n,s): (root/'src'/n).write_text(s)
def cut(s,a,b): return s[s.index(a):s.index(b,s.index(a))]
def rep(s,a,b,n=1):
 if s.count(a)!=n: raise RuntimeError(f'expected {n}, got {s.count(a)}: {a[:100]}')
 return s.replace(a,b)
for n in ['TorsoClearance.h','JumpBodyBlend.h','ControllerBodyAnchor.h']:
 shutil.copy2(source/n,root/'src'/n)
s=read('BodyFollower.h');new=cut((source/'BodyFollower.h').read_text(),'struct BodyFollower {','struct RoomscaleFollower {')
old=cut(s,'struct BodyFollower {','struct RoomscaleFollower {')
methods=cut(old,'    // Cached yaw belongs','    void Update(')
new=rep(new,'    void Update(',methods+'    void Update(')
write('BodyFollower.h',rep(s,old,new))
s=read('FirstPersonBodyIK.h');layer=cut((source/'FirstPersonBodyIK.h').read_text(),'// A final visual leg layer','} // namespace tr::firstperson')
write('FirstPersonBodyIK.h',rep(s,'} // namespace tr::firstperson',layer+'} // namespace tr::firstperson'))
s=read('ControllerBodyAnchor.inl');new=(source/'ControllerBodyAnchor.inl').read_text().split('void BodyRenderTrackingOffset')[1]
write('ControllerBodyAnchor.inl',s+'\nvoid BodyRenderTrackingOffset'+new)
s=read('FirstPersonClearance.h');write('FirstPersonClearance.h',rep(s,'namespace tr::firstperson {','namespace tr::firstperson {\n// Small horizontal reserve reduction; vertical protection stays at 64 units.\ninline constexpr int EyeWallRadius = 56;\n'))
s=read('FirstPersonStabilization.h');ref=(source/'FirstPersonStabilization.h').read_text()
s=rep(s,cut(s,'struct StanceEye {','struct GroundEye {'),cut(ref,'struct GripEyeAlignment {','struct GroundEye {'))
write('FirstPersonStabilization.h',s)
s=read('PhysicalHolster.h');ref=(source/'PhysicalHolster.h').read_text()
s=rep(s,'drawing=false, blockTrigger=false;','drawing=false, blockTrigger=false, nearHolster=false;')
s=rep(s,'    bool WeaponEligible(',cut(ref,'    bool Transferring(','    bool WeaponEligible(')+'    bool WeaponEligible(')
s=rep(s,'        if(p.claimed) {','        if(p.claimed) {\n            p.nearHolster=inReach;\n            if(p.drawing || inReach) p.blockTrigger=true;')
s=rep(s,'!trigger && !p.claimed','!trigger && !Transferring(h)');s=rep(s,'return Has(h) && !p.claimed','return Has(h) && !Transferring(h)');write('PhysicalHolster.h',s)
s=read('FirstPerson.cpp');ref=(source/'FirstPerson.cpp').read_text()
s=rep(s,'#include "JumpArmIK.h"','#include "JumpArmIK.h"\n#include "JumpBodyBlend.h"')
s=rep(s,'stabilization::StanceEye g_stanceEye;','stabilization::StanceEye g_stanceEye;\nstabilization::GripEyeAlignment g_gripEye;')
s=rep(s,'firstperson::GroundGaitReference g_jumpBodyReference;','firstperson::GroundGaitReference g_jumpBodyReference;\nfirstperson::JumpBodyBlend g_jumpBodyBlend;')
s=rep(s,'void BodyTrackingOffset(float& right,float& forward,bool physical=false);','void BodyTrackingOffset(float& right,float& forward,bool physical=false);\nvoid BodyRenderTrackingOffset(float& right,float& forward);')
s=rep(s,'void ResetBodyFollower() {','void ResetBodyFollower(bool preserveFit=false) {')
a=cut(s,'void ResetBodyFollower(bool','\n\nint BoundGame()')
b=a.replace('g_torsoSurface.Reset();','if(!preserveFit) g_torsoSurface.Reset();').replace('g_groundTorso.Reset();','if(!preserveFit) g_groundTorso.Reset();').replace('g_bodySize.Reset();g_bodySizeObject=-1;','if(!preserveFit) { g_bodySize.Reset();g_bodySizeObject=-1; }').replace('g_mountCamera.Reset();','g_mountCamera.Reset();g_gripEye.Reset();').replace('g_jumpLanding.Reset();','g_jumpBodyBlend.Reset();g_jumpLanding.Reset();')
s=rep(s,a,b)
# Only final X/Z placement uses the cosmetic render offset.
for start,end in [('bool FitAirborneBodyPalette(', 'motiongun::Vec FixedBodyPlacement('),('motiongun::Vec FixedBodyPlacement(','float AirborneBodyScale(')]:
 a=cut(s,start,end);b=a.replace('BodyTrackingOffset(view.x,view.z);','BodyRenderTrackingOffset(view.x,view.z);');s=rep(s,a,b)
helper=cut(ref,'bool BlendJumpBody(','bool FitAirborneVisualBody(').replace('g_headingBase','g_heading.base')
s=rep(s,'bool FitAirborneVisualBody(',helper+'bool FitAirborneVisualBody(')
s=rep(s,'    if(size==1.f && !measured && !uprightJumpReference) { g_torsoClearance.Reset();return true; }\n','')
a=cut(s,'bool FitAirborneVisualBody(','float VisualBodyPostureDrop(');b=a.replace('    if(measured) {','    if(!BlendJumpBody(item,obj,posed,camera,1)) return false;\n    if(measured) {');s=rep(s,a,b)
s=rep(s,'float VisualBodyPostureDrop(uint8_t* item) {\n    const float drop=VR().FirstPersonPostureDrop();',cut(ref,'float VisualBodyPostureDrop(uint8_t* item) {','    // Native fall landings'))
a=cut(s,'bool FitNativeLandingBody(','void UpdateLandingIKState(');insert=cut(ref,'    // Observe the authored impact pose','    if(Cfg().firstPersonDriftLog && g_bodySkinScope')
b=rep(a,'    if(Cfg().firstPersonDriftLog && g_bodySkinScope',insert+'    if(Cfg().firstPersonDriftLog && g_bodySkinScope');s=rep(s,a,b)
s=rep(s,'if(!FullBodyIKReady() && !airborneFit) {','if(!FullBodyIKReady() && !airborneFit) {\n        g_jumpBodyBlend.Reset();')
a=cut(s,'bool ApplyFullBodyIK(','bool ApplyArmIK(');b=a
insert=cut(ref,'    // Physical walking leaves native Lara in STOP.','    if(grip) {\n        if(!firstperson::SolveBody')
b=rep(b,'    if(grip) {\n        if(!firstperson::SolveBody',insert+'    if(grip) {\n        if(!firstperson::SolveBody')
b=rep(b,'grounded,g_bodyFollower.phase,(standing || landing) ? 0.f : g_bodyFollower.stepWeight,posed,upright,','grounded,0,0,posed,upright,')
b=rep(b,'    if(!g_torsoPose.Update(VR().PoseSerial(),TurnTime(),reference,eyeReference,quiet,grip,filtered,forward,\n        quiet,VisualBodyPostureDrop(item),contacts,landing)) return false;',cut(ref,'    const bool stanceChanging=','    for(int j=0;j<15;++j) { posed[j]=filtered[j]'))
b=rep(b,'    for(auto& joint:posed) joint.origin=Add(joint.origin,placement);','    for(auto& joint:posed) joint.origin=Add(joint.origin,placement);\n    if(!BlendJumpBody(item,obj,posed,cameraOffset,0)) return false;')
b=rep(b,'mainBody,&g_torsoSurface,BodyControllersStationary()))','mainBody,&g_torsoSurface,BodyControllersStationary() && !g_stanceEye.transition))')
b=rep(b,'quiet ? 0.f : g_bodyFollower.stepWeight,','roomscaleGait,')
insert=cut(ref,'    // Add inferred steps only after','    // Validate every correction')
b=rep(b,'    // Validate every correction',insert+'    // Validate every correction');s=rep(s,a,b)
s=rep(s,'g_holsters.hand[hand].claimed || g_holsters.hand[hand].blockTrigger','g_holsters.Transferring(hand) || g_holsters.hand[hand].blockTrigger')
# Target collection already has ladder wall handling; change only eye radius.
a=cut(s,'void ClampRenderedHeadToCollision(','void ClampLowAnimationCameraToFloor(')
b=rep(a,'coll.radius=64;','coll.radius=firstperson::EyeWallRadius;');s=rep(s,a,b)
# Native grip alignment, with collection-specific state guards.
insert=cut(ref,'    // Standing body fitting follows the retained tracking origin;','    if(Cfg().firstPersonMovementStabilization && joint==14')
insert=insert.replace('g_headingBase','g_heading.base').replace('locomotion::IsMonkeyBarState(state)','(BoundGame()==3 && locomotion::IsMonkeyBarState(state))').replace('locomotion::IsLadderState(state)','locomotion::IsLadderState(BoundGame(),state)').replace('locomotion::IsLedgeMountState(state)','locomotion::IsLedgeMountState(state,BoundGame())')
s=rep(s,'            UpdateLocomotion(*pose);','            UpdateLocomotion(*pose);\n'+insert.replace('state','gripState').replace('    // Standing body','    const int gripState=*reinterpret_cast<const int16_t*>(item+off::item_anim_state);\n    // Standing body'))
s=rep(s,'            g_stanceEye.Reset();\n            g_bodyVisualOffset={};','            g_stanceEye.Reset();g_gripEye.Reset();\n            g_bodyVisualOffset={};')
a='void FirstPersonTrackingOriginChanged(float yawCorrection) {\n    ResetBodyFollower();ResetPhysicalHolsters();'
b='''void FirstPersonTrackingOriginChanged(float yawCorrection) {
    // Tracking origins change coordinates, not the established model fit.
    const bool preserveFit=g_active && g_scenePoseValid && g_groundTorso.valid &&
        std::fabs(g_groundTorso.units-LiveWorldUnitsPerMetre())<.01f;
    ResetBodyFollower(preserveFit);ResetPhysicalHolsters();
    g_autoBodyCalibration.pending=g_autoBodyCalibration.waiting=false;'''
s=rep(s,a,b)
write('FirstPerson.cpp',s)
# Register the shared header; existing TorsoReach project entry stays untouched.
p=root/'TombRaiderVR.vcxproj';s=p.read_text();s=rep(s,'<ClInclude Include="src\\JumpArmIK.h" />','<ClInclude Include="src\\JumpArmIK.h" />\n    <ClInclude Include="src\\JumpBodyBlend.h" />');p.write_text(s)
print('Applied shared and collection-specific body/input ports')
