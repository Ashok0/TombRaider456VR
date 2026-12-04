from pathlib import Path
import shutil
root=Path('build/headset-roomscale')
stage=root/'123-work'
# Fresh staging from actual source, preserving all collection-specific changes.
shutil.copytree('C:/dev/TombRaider123VR/src',stage/'src',dirs_exist_ok=True)
shutil.copytree('C:/dev/TombRaider123VR/third_party',stage/'third_party',dirs_exist_ok=True)
shutil.copytree('C:/dev/TombRaider123VR/TombRaiderVRBindings',stage/'TombRaiderVRBindings',dirs_exist_ok=True)
for name in ['TombRaiderVR.vcxproj','TombRaiderVR.vcxproj.filters']:
    if Path('C:/dev/TombRaider123VR',name).exists(): shutil.copy2(Path('C:/dev/TombRaider123VR',name),stage/name)
p=Path('src/ControllerBodyAnchor.h')
(stage/'src/ControllerBodyAnchor.h').write_text(p.read_text().replace('return BodyAngle(follower.yaw-follower.base);','return follower.TrackingYaw();'))
for source in [Path('src'),stage/'src']:
    p=source/'ControllerBodyAnchor.inl'
    s=p.read_text().replace('g_active && g_haveHeading && VR().HeadPose(head) &&\n        VR().ControllerPose(0,left) && VR().ControllerPose(1,right);','g_active && g_haveHeading && VR().HeadPose(head);\n    // Hand tracking is independent of horizontal roomscale tracking.\n    VR().ControllerPose(0,left);VR().ControllerPose(1,right);')
    start=s.index('        const auto& estimate=g_controllerBodyAnchor.motion;')
    end=s.index('        LogF("body-height:',start)
    s=s[:start]+'''        LogF("body-roomscale: %llu headset=(%.6f,%.6f) target-yaw=%.6f moving=%d",
            frame,g_controllerBodyAnchor.head.x,g_controllerBodyAnchor.head.z,
            g_controllerBodyAnchor.yaw,int(g_controllerBodyAnchor.translating));
'''+s[end:]
    p.write_text(s)
    p=source/'FirstPerson.cpp';s=p.read_text()
    start=s.index('    // Fixed physical hands prohibit roomscale root consumption')
    end=s.index('    Vec pending;',start)
    s=s[:start]+'''    // Consume horizontal HMD displacement even after the headset stops.
    // A controller/intent gate here can strand pending collision movement.
'''+s[end:]
    s=s.replace('// Controller agreement already distinguishes a step from a lean.\n            // Do not require another 15 cm of travel after that decision.', '// Headset displacement is authoritative. Keep only the configured\n            // positional deadzone, with the existing collision sweep and speed cap.')
    p.write_text(s)

