from pathlib import Path
import shutil

root=Path('C:/dev/TombRaider456VR')
work=root/'build/latest-123-port/work'
def replace(text, old, new):
    assert text.count(old)==1, (old[:100],text.count(old))
    return text.replace(old,new)
def section(text, start, end):
    return text[text.index(start):text.index(end,text.index(start))]
def write(path,text):
    path.write_text(text,encoding='utf-8',newline='\r\n')

src=(root/'src/FirstPerson.cpp').read_text()
p=work/'src/FirstPerson.cpp'; dst=p.read_text()
dst=replace(dst,'#include "TorsoClearance.h"','#include "TorsoClearance.h"\n#include "TorsoReach.h"')
old=section(dst,'// Ladder contacts remain native.','locomotion::Vec BodyRenderOffset()')
new=section(src,'// Climbing contacts remain native','locomotion::Vec BodyRenderOffset()')
new=new.replace('locomotion::IsLadderState(*reinterpret_cast<const int16_t*>(item+off::item_anim_state))','IsLadder(item)')
# The game-aware grip classifier is defined below this helper in TR1-3.
new=new.replace('FullBodyGripState(item)','locomotion::IsLedgeArmsOnlyState(*reinterpret_cast<const int16_t*>(item+off::item_anim_state),BoundGame())')
dst=replace(dst,old,new)
new=section(src,'    const bool animatedSidearms=SidearmAnimationActive();\n    Frame trackedBodyHands','    if(mainBody && Cfg().firstPersonDriftLog)')
new=new.replace('GunBasis controller{}','motiongun::Basis controller{}')
dst=replace(dst,'    Frame reachReference[2][3]{};\n    const bool animatedSidearms=SidearmAnimationActive();','    Frame reachReference[2][3]{};')
dst=replace(dst,'    } else if(mainBody) g_torsoClearance.Reset();\n    if(mainBody && Cfg().firstPersonDriftLog)',
    '    } else if(mainBody) g_torsoClearance.Reset();\n'+new+'    if(mainBody && Cfg().firstPersonDriftLog)')
dst=replace(dst,'            motiongun::Basis controller{};if(!BuildControllerWrist(hand,target,controller)) return false;\n            // All tracked hands',
    '            target=trackedBodyHands[hand];\n            // All tracked hands')
dst=replace(dst,'            // for unarmed hands or other equipped weapons.\n            target.origin=Sub(target.origin,cameraOffset);','            // for unarmed hands or other equipped weapons.')
old=section(dst,'    const Frame shift{firstperson::IdentityBasis(),{g_ladderTorsoOffset.x','    for(int i=0;i<count;++i) {')
new=section(src,'    Frame native[15]{};\n    bool present[15]{}','    for(int i=0;i<count;++i) {')
new=new.replace('JointPoint(item,reference,0,0,0)','NativeJointPoint(item,reference)').replace('JointPoint(item,joint,0,0,0)','NativeJointPoint(item,joint)')
dst=replace(dst,old,new)
dst=replace(dst,'firstperson::SolveBody(native,headDelta,headRotation,forward,scale,posed)',
    'firstperson::SolveBody(native,headDelta,headRotation,forward,scale,posed,true)')
dst=replace(dst,'firstperson::SolveGripArm(authored,posed[first].origin,pole,solved)',
    'firstperson::SolveGripArm(authored,posed[first].origin,pole,solved,true)')
write(p,dst)

p=work/'src/FirstPersonIK.h';dst=p.read_text();srcIK=(root/'src/FirstPersonIK.h').read_text()
dst=replace(dst,section(dst,'    // Grow gradually over the last 10%', '    float lengths[2]'),
    section(srcIK,'    // Keep ordinary reaches at their fitted length.', '    float lengths[2]'))
write(p,dst)

# Shared chest limiting is needed before TR1-3's native-grip arm solver:
# independently clamping each shoulder would detach it from the moved torso.
p=work/'src/FirstPersonBodyIK.h';dst=p.read_text();body=(root/'src/FirstPersonBodyIK.h').read_text()
shared=section(body,'// Move the coherent chest/pelvis','inline bool SolveBody(')
dst=replace(dst,'inline bool SolveBody(',shared+'inline bool SolveBody(')
dst=replace(dst,'Frame (&posed)[15]) {\n    if (!std::isfinite(scale)', 'Frame (&posed)[15],bool fixedHands=false) {\n    if (!std::isfinite(scale)')
dst=replace(dst,'    const Basis torso=Multiply(RotationMatrix(AxisRotation({0,1,0},yaw)),lean);',
    section(body,'    Basis torso=Multiply(RotationMatrix(AxisRotation({0,1,0},yaw)),lean);','    const Vec pivot=native[7].origin;').rstrip())
dst=replace(dst,'Vec fallbackPole,Frame (&posed)[3]) {','Vec fallbackPole,Frame (&posed)[3],bool connectedShoulder=false) {')
dst=replace(dst,'    const Vec shift=Scale(offset,ArmClearanceFraction(native,offset));',
    '    // A fixed-hand body solve already limits chest and both sockets together.\n'
    '    // Do not clamp its shoulder a second time independently of the torso.\n'
    '    const Vec shift=connectedShoulder ? offset : Scale(offset,ArmClearanceFraction(native,offset));')
write(p,dst)
shutil.copy2(root/'src/TorsoReach.h',work/'src/TorsoReach.h')
shutil.copy2(root/'tools/torso_reach_tests.cpp',work/'tests/torso_reach_tests.cpp')
p=work/'TombRaiderVR.vcxproj'; dst=p.read_text()
dst=replace(dst,'    <ClInclude Include="src\\TorsoClearance.h" />','    <ClInclude Include="src\\TorsoClearance.h" />\n    <ClInclude Include="src\\TorsoReach.h" />')
write(p,dst)
print('Ported torso assistance, reach curve and connected climbing clearance.')
