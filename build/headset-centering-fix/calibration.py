from pathlib import Path
p=Path('build/headset-centering-fix/123-work/src/FirstPerson.cpp');s=p.read_text()
old='''                ResetBodyFollower();ResetPhysicalHolsters();g_groundEye.Reset();g_stanceEye.Reset();
                ResetPhysicalFlareThrow(); VR().RecenterHead();g_dragPrevious=g_dragCurrent=g_dragShown={};
                Log("firstperson: standing body recalibrated after level/water transition");'''
new='''                // Delayed standing-height fitting must not re-zero physical
                // walking or discard the established horizontal camera/pivot.
                locomotion::Vec horizontal{};VR().FirstPersonViewOffset(horizontal.x,horizontal.z);
                const auto bodyAnchor=g_controllerBodyAnchor;
                ResetBodyFollower();ResetPhysicalHolsters();g_stanceEye.Reset();
                ResetPhysicalFlareThrow(); VR().RecenterHead();
                VR().ConsumeHeadFloorOffset(-horizontal.x,-horizontal.z);
                g_controllerBodyAnchor=bodyAnchor;
                // Keep g_groundEye's established horizontal fit and the drag
                // counters: interpolation may still owe accepted movement.
                Log("firstperson: standing body recalibrated after level/water transition");'''
assert old in s;s=s.replace(old,new);p.write_text(s)
