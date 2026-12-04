from pathlib import Path
import shutil
root=Path('build/headset-pivot-fix');stage=root/'123-work'
for name in ['src','third_party','TombRaiderVRBindings']:
 shutil.copytree(Path('C:/dev/TombRaider123VR')/name,stage/name,dirs_exist_ok=True)
shutil.copy2('C:/dev/TombRaider123VR/TombRaiderVR.vcxproj',stage/'TombRaiderVR.vcxproj')
(stage/'src/ControllerBodyAnchor.h').write_text(Path('src/ControllerBodyAnchor.h').read_text().replace('return BodyAngle(follower.yaw-follower.base);','return follower.TrackingYaw();'))
for source in [Path('src'),stage/'src']:
 p=source/'ControllerBodyAnchor.inl';s=p.read_text().replace('const bool tracked=Cfg().firstPersonFullBodyIK && Cfg().firstPersonMovementStabilization &&','const bool tracked=Cfg().firstPersonMovementStabilization &&')
 s=s.replace('body-roomscale: %llu headset=(%.6f,%.6f) target-yaw=%.6f moving=%d','body-roomscale: %llu pivot-eye=(%.6f,%.6f) target-yaw=%.6f moving=%d')
 p.write_text(s)
 p=source/'FirstPerson.cpp';s=p.read_text();start=s.index('    // Consume horizontal HMD displacement even after the headset stops.')
 end=s.index('    const float scale = LiveWorldUnitsPerMetre();',start)
 s=s[:start]+'''    // Consume physical pivot translation even after the headset stops. The
    // camera keeps the raw eye pose; its rotation about the neck is not a step.
    Vec pending;
    BodyTrackingOffset(pending.x,pending.z,true);
'''+s[end:];p.write_text(s)
