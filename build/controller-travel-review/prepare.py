from pathlib import Path
import shutil,hashlib,json
root=Path(__file__).resolve().parent
repo=root.parents[1]
source=Path('C:/dev/TombRaider123VR')
stage=root/'123-work'
stage.mkdir(exist_ok=True)
for name in ['src','third_party','TombRaiderVRBindings','tests']:
    shutil.copytree(source/name,stage/name,dirs_exist_ok=True)
shutil.copy2(source/'TombRaiderVR.vcxproj',stage/'TombRaiderVR.vcxproj')
changed=[]
def write(name,text):
    (stage/name).write_text(text)
    changed.append(name)
def replace(name,old,new):
    text=(stage/name).read_text()
    assert text.count(old)==1,(name,old,text.count(old))
    write(name,text.replace(old,new))
write('src/ControllerBodyAnchor.h',(repo/'src/ControllerBodyAnchor.h').read_text().replace('return BodyAngle(follower.yaw-follower.base);','return follower.TrackingYaw();'))
write('src/ControllerTravel.h',(repo/'src/ControllerTravel.h').read_text())
replace('src/BodyFollower.h','bool allowHeldTurn=false) {','bool allowHeldTurn=false,bool fixedRoomscalePivot=false) {')
replace('src/BodyFollower.h','if(pivotFootprint && holdPhysical && !moving) root=','if(pivotFootprint && holdPhysical && !moving && (!fixedRoomscalePivot || artificialYaw!=base)) root=')
replace('src/BodyFollower.h','if(pivotFootprint && physical!=0) {','if(pivotFootprint && physical!=0 && !fixedRoomscalePivot) {')
replace('src/BodyFollower.h','if(pivotFootprint) goal=Add(Flat(turnPivot),YawVector(Sub(goal,Flat(turnPivot)),turn));','if(pivotFootprint && !fixedRoomscalePivot) goal=Add(Flat(turnPivot),YawVector(Sub(goal,Flat(turnPivot)),turn));')
replace('src/BodyFollower.h','goal=Add(Flat(turnPivot),YawVector(Sub(goal,Flat(turnPivot)),change));','if(!fixedRoomscalePivot) goal=Add(Flat(turnPivot),YawVector(Sub(goal,Flat(turnPivot)),change));')
replace('src/BodyFollower.h','        const Vec offset=holdPhysical && !moving ? Vec{} : Flat(Sub(goal,root));','        if(fixedRoomscalePivot && holdPhysical && !moving) root=Flat(goal);\n        const Vec offset=holdPhysical && !moving ? Vec{} : Flat(Sub(goal,root));')

old=(stage/'src/ControllerBodyAnchor.inl').read_text()
new=(repo/'src/ControllerBodyAnchor.inl').read_text()
write('src/ControllerBodyAnchor.inl',old[:old.index('void BodyRenderTrackingOffset(')]+new[new.index('void BodyRenderTrackingOffset('):])
replace('src/FirstPerson.cpp','locomotion::Vec bodyView{};BodyTrackingOffset(bodyView.x,bodyView.z);','locomotion::Vec bodyView{};BodyRenderTrackingOffset(bodyView.x,bodyView.z);')
replace('src/FirstPerson.cpp','const float bodyYaw=g_bodyFollower.valid ? g_bodyFollower.yaw : nativeHeading;\n        const auto standingOffset=locomotion::Rotate(g_groundEye.bodyLocal,bodyYaw);','const float bodyYaw=g_bodyFollower.valid ? g_bodyFollower.WorldYaw(g_heading.base) : nativeHeading;\n        const auto standingOffset=locomotion::Rotate(g_groundEye.bodyLocal,bodyYaw);')

replace('src/FirstPerson.cpp','locomotion::Wrap(g_heading.base+g_controllerBodyAnchor.heading.target) : NAN,g_controllerBodyAnchor.rotating);','locomotion::Wrap(g_heading.base+g_controllerBodyAnchor.heading.target) : NAN,g_controllerBodyAnchor.rotating,g_controllerBodyAnchor.valid);')
tests=['body_position_ownership_tests.cpp','build_body_position_ownership_tests.cmd','body_position_ownership_capture.log','opposed_stance_tests.cpp','physical_turn_centering_test.cpp','recorded_hands_out_regression.inl','recorded_planted_glance_regression.inl','slow_roomscale_tests.cpp','pitched_glance_regression.inl']
for name in tests:write('tests/'+name,(repo/'tools'/name).read_text())
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
manifest=[{'path':name,'before':sha(source/name) if (source/name).exists() else None,'after':sha(stage/name)} for name in sorted(set(changed))]
(root/'source-deployment.json').write_text(json.dumps(manifest,indent=2))
shutil.copy2(repo/'build/turn-glance-transition/install.py',root/'install.py')
print('Staged TR1-3 source changes:',len(manifest))
