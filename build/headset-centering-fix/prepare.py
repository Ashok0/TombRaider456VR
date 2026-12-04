from pathlib import Path
import shutil
root=Path('build/headset-centering-fix');stage=root/'123-work'
for name in ['src','third_party','TombRaiderVRBindings']:
 shutil.copytree(Path('C:/dev/TombRaider123VR')/name,stage/name,dirs_exist_ok=True)
shutil.copy2('C:/dev/TombRaider123VR/TombRaiderVR.vcxproj',stage/'TombRaiderVR.vcxproj')
(stage/'src/ControllerBodyAnchor.h').write_text(Path('src/ControllerBodyAnchor.h').read_text().replace('return BodyAngle(follower.yaw-follower.base);','return follower.TrackingYaw();'))
for source in [Path('src'),stage/'src']:
 p=source/'ControllerBodyAnchor.inl';s=p.read_text();s=s.replace('// The horizontal right axis retains head turns during a downward\n        // glance, where locomotion yaw is frozen and gaze yaw loses rotation.', '// Keep the legacy right-axis sample for log/replay compatibility.\n        // The adapter uses full-pose forward heading whenever it is available.')
 p.write_text(s)
