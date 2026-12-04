from pathlib import Path
p=Path('experimental/roomscale/README.txt');s=p.read_text()
s=s.replace('movement. The HMD owns horizontal translation and supplies the facing target.', 'movement. The HMD supplies the facing target and geometric neck-pivot translation.')
s=s.replace('FirstPerson.cpp DragBody consumes the remaining horizontal tracking offset', 'FirstPerson.cpp DragBody consumes the remaining horizontal neck-pivot offset')
s=s.replace('- Actual horizontal headset displacement is positional input, including head\n  motion during a glance or lean. No inference about planted feet is attempted.', '''- Body translation is the HMD position minus the change in its neck-to-eye
  lever. The existing FirstPersonRoomscaleNeckMetres sets the forward lever;
  its vertical component is 8 cm at the default 15 cm forward distance. Full
  HMD orientation accounts for yaw, pitch and roll. This is an anatomical
  approximation, not a feet/step/glance classifier or a fitted motion history.
- The camera retains the raw HMD pose. The neck arc affects neither camera
  tracking nor vertical calibration. Body rendering and collision consumption
  share the corrected horizontal pivot, including when full-body IK is off.
- Walking while turning remains direct translation; no controller gate or
  confirmation delay is introduced.''')
s=s.replace('- Pure yaw without HMD translation cannot invent pelvis translation.', '- Rotation about a stationary neck pivot cannot invent pelvis translation.\n  The old fixed-eye rotation fixture did not model the real headset arc.')
s=s.replace('tools\\build_headset_roomscale_tests.cmd','tools\\build_headset_pivot_tests.cmd')
s=s.replace('build/headset-roomscale/123-work/src','build/headset-pivot-fix/123-work/src')
s=s.replace('Tests replay all seven recordings and their mirrors under the NEW contract;', 'Tests replay the previous recordings, latest reported rotation capture and\ntheir mirrors, preserving full HMD orientation including roll;')
s=s.replace('build/headset-roomscale/validation.json','build/headset-pivot-fix/validation.json')
s += '''
Pivot regression coverage
The geometric fixture rotates a headset around a fixed neck through yaw,
pitch and roll, with and without simultaneous translation. It reproduces the
old build's defect (the saved old header fails the new fixture). Runtime tests
also check the final mesh at intermediate angles, not just 360-degree endpoints,
and collision-root consumption with IK on/off and both controllers missing.
The recorded captures have no measured neck/foot ground truth; they validate
pose accounting and controller independence, not exact user anatomy.
'''
p.write_text(s)
Path('tools/build_headset_roomscale_tests.cmd').write_text('@echo off\nrem Run the current geometric-pivot and translation regression suites.\ncall tools\\build_headset_pivot_tests.cmd %*\nexit /b %ERRORLEVEL%\n')
