from pathlib import Path
import shutil,hashlib,json
root=Path(__file__).resolve().parent
repo=root.parents[1]
source=Path('C:/dev/TombRaider123VR')
stage=root/'123-work';stage.mkdir(exist_ok=True)
for name in ['src','third_party','TombRaiderVRBindings','tests']:
    shutil.copytree(source/name,stage/name,dirs_exist_ok=True)
shutil.copy2(source/'TombRaiderVR.vcxproj',stage/'TombRaiderVR.vcxproj')
changed=[]
def write(name,text):
    (stage/name).write_text(text);changed.append(name)
for name in ['ControllerBodyAnchor.h','CoherentBodyMotion.h','InspectionStepEvidence.h','InspectionTravelEvidence.h','TrackedInspectionMotion.h']:
    text=(repo/'src'/name).read_text()
    if name=='ControllerBodyAnchor.h':text=text.replace('return BodyAngle(follower.yaw-follower.base);','return follower.TrackingYaw();')
    write('src/'+name,text)
name='src/ControllerBodyAnchor.inl';text=(stage/name).read_text()
old='    g_controllerBodyAnchor.Update(frame,time,'
new='''    motiongun::Basis orientations[3]{};
    const vr::HmdMatrix34_t* poses[]={&head,&left,&right};
    for(int device=0;device<3;++device) for(int row=0;row<3;++row) for(int col=0;col<3;++col)
        orientations[device].r[row][col]=poses[device]->m[row][col];
    g_controllerBodyAnchor.Update(frame,time,'''
assert text.count(old)==1
text=text.replace(old,new)
old='std::atan2(head.m[2][0],head.m[0][0]));'
new='std::atan2(head.m[2][0],head.m[0][0]),orientations);'
# The second occurrence is a diagnostic log argument, not the Update call.
assert text.count(old)==2
text=text.replace(old,new,1);write(name,text)
for name in ['inspection_pose_tests.cpp','build_inspection_pose_tests.cmd','inspection_pose_capture.log','inspection_pose_steps_capture.log']:
    write('tests/'+name,(repo/'tools'/name).read_text())
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
manifest=[{'path':name,'before':sha(source/name) if (source/name).exists() else None,'after':sha(stage/name)} for name in changed]
(root/'source-deployment.json').write_text(json.dumps(manifest,indent=2))
shutil.copy2(repo/'build/controller-travel-review/install.py',root/'install.py')
print('Staged TR1-3 source changes:',len(manifest))
