from pathlib import Path
import shutil
legacy=Path('experimental/roomscale/legacy');legacy.mkdir(exist_ok=True)
shutil.copy2('build/headset-roomscale/ControllerBodyAnchor.h',legacy/'ControllerBodyAnchor.h')
shutil.copy2('src/RoomscaleMotion.h',legacy/'RoomscaleMotion.h')
# Retain the classifier test/replay for historical reproduction, not acceptance
# of the new displacement-based policy.
for name in ['behavior_test.cpp','replay.cpp']:
 p=Path('experimental/roomscale')/name
 s=p.read_text().replace('#include "ControllerBodyAnchor.h"','#include "legacy/ControllerBodyAnchor.h"')
 p.write_text(s)
p=Path('experimental/roomscale/README.txt')
old=p.read_text();(legacy/'README-before-headset-following.txt').write_text(old)
p.write_text('''Headset-driven roomscale (2026-11-29)

The active tracking adapter is src/ControllerBodyAnchor.h. It no longer imports
RoomscaleMotion.h or uses turn/step/glance classification. Its legacy type name
is retained for integration compatibility. Controllers drive hands, not root
movement. The HMD owns horizontal translation and supplies the facing target.

FirstPerson.cpp DragBody consumes the remaining horizontal tracking offset
through the existing native collision sweep, independent of full-body IK and
controller tracking. It retains the configured positional deadzone and movement
speed cap. The VR origin consumes only accepted, displayed movement once.
Vertical calibration, body proportions and collision queries are unchanged.

This follows the design of REFramework's update_player_roomscale and
update_player_body_rotation at revision 22c713cef9372b918c08d3c0550fcec0ea6714e4.
TR keeps its own sweep/consumption implementation, not RE Engine's transform
writes or native IkLeg. This is a conceptual adaptation, not a code transplant.

Behavior contract
- Actual horizontal headset displacement is positional input, including head
  motion during a glance or lean. No inference about planted feet is attempted.
- Headset yaw supplies a smooth body-facing target; there is no 8-degree
  acquisition gate or controller agreement requirement. Glances can turn the body.
- Pure yaw without HMD translation cannot invent pelvis translation.
- Hand tracking loss or independent arm gestures cannot veto roomscale.
- Camera height and recentering keep their existing ownership.

Validation
  tools\\build_headset_roomscale_tests.cmd
  tools\\build_headset_roomscale_tests.cmd 123
  tools\\build_headset_roomscale_runtime_tests.cmd
  build\\glance-tail-fix\\runtime.cmd
The 123 argument uses build/headset-roomscale/123-work/src (staged from the
actual TR1-3 tree). The restart runner now forwards to the headset tests.
Tests replay all seven recordings and their mirrors under the NEW contract;
old assertions demanding zero movement during genuine HMD displacement no
longer describe the requested behavior. Runtime tests exercise the TR4/5 native
sweep with IK on/off and controllers absent, plus final mesh and recenter height.
They are not a substitute for trying both builds in the headset.

Historical classifier experiments
The old fit/behavior/replay scripts and strict glance/turn/step acceptance
checks are retained for investigation. behavior_test.cpp and replay.cpp now
explicitly include legacy/ControllerBodyAnchor.h so they cannot be mistaken for
tests of the active policy. legacy/README-before-headset-following.txt preserves
the prior contract and its known failures. src/RoomscaleMotion.h is inactive.

Build and installation evidence: build/headset-roomscale/validation.json and
installed.json. Both installed DLL/PDB pairs and TR1-3 source edits are backed
up before deployment; active INIs are preserved.
''')
Path('tools/build_roomscale_restart_tests.cmd').write_text('@echo off\nrem The intent classifier was retired in favor of headset displacement.\ncall tools\\build_headset_roomscale_tests.cmd %*\nexit /b %ERRORLEVEL%\n')
