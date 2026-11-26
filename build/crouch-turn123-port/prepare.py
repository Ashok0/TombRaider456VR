from pathlib import Path
import shutil,json,hashlib
source=Path('C:/dev/TombRaider123VR');stage=Path('build/crouch-turn123-port/work')
for directory in ['src','tests','tools','TombRaiderVRBindings','third_party/openvr/headers']:
 shutil.copytree(source/directory,stage/directory,dirs_exist_ok=True)
shutil.copy2(source/'TombRaiderVR.vcxproj',stage/'TombRaiderVR.vcxproj')
paths=['src/ControllerBodyAnchor.h','src/ControllerBodyAnchor.inl','tests/crouch_transition_test.cpp','tests/crouch_turn_tests.cpp']
manifest=[dict(path=p,original=hashlib.sha256((source/p).read_bytes()).hexdigest() if (source/p).exists() else None) for p in paths]
Path('build/crouch-turn123-port/manifest.json').write_text(json.dumps(manifest,indent=2))
shutil.copy2('tools/crouch_turn_tests.cpp',stage/'tests/crouch_turn_tests.cpp')
# Adapt the production-adapter regression to the TR1-3 fixture and yaw frame.
text=Path('tools/crouch_transition_test.cpp').read_text()
block=text[text.index('    // Armed crouch draws only hands.'):text.index('    std::printf("PASS:')]
block=block.replace('for(int which:{0,1})','for(int which:{1,2,3})')
block=block.replace('reset(which,2,0,0);g_headingBase=0;', 'TransitionSetup(2,0,0,true,which);g_heading.base=0;')
block=block.replace('clock.Advance(1./hz);++VR().m_poseSerial;Head(yaw+glance);', '''clock.Advance(1./hz);++VR().m_poseSerial;testHeadYaw=yaw+glance;testViewRise=-drop;
            VR().m_poseValid=true;
            VR().m_rawHeadPose={};VR().m_rawHeadPose.m[1][1]=1;
            VR().m_rawHeadPose.m[0][0]=VR().m_rawHeadPose.m[2][2]=std::cos(testHeadYaw);
            VR().m_rawHeadPose.m[0][2]=-std::sin(testHeadYaw);VR().m_rawHeadPose.m[2][0]=std::sin(testHeadYaw);''')
block=block.replace('VR().m_rawControllerPose','testControllerPose')
block=block.replace('state=goal=71;', 'Field<int16_t>(18)=Field<int16_t>(20)=which==3 ? 71 : 2;')
block=block.replace('state=goal=2;', 'Field<int16_t>(18)=Field<int16_t>(20)=2;')
p=stage/'tests/crouch_transition_test.cpp';t=p.read_text();t=t.replace('    std::printf("PASS:',block+'    std::printf("PASS:');p.write_text(t)
