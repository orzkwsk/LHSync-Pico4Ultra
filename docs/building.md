# Building

Windows: Visual Studio 2022 or 2026 (x64 C++), CMake 3.24 (4.2 for Visual Studio 2026), Python 3.
Linux: g++ 11, CMake 3.24, Ninja, Python 3, SDL2.

```
cmake --preset windows -DLHSYNC_REPOSITORY=orzkwsk/LHSync-Pico4Ultra
cmake --build build/windows --config Release --parallel
ctest --test-dir build/windows -C Release --output-on-failure
```

Linux: `cmake --preset linux -DLHSYNC_REPOSITORY=orzkwsk/LHSync-Pico4Ultra`, `cmake --build build/linux`.

Quest and Steam Frame headset parts (Android NDK for Quest, Zig for the Steam Frame; an aarch64 Linux PC uses its own compiler):

```
python tools/build_headsets.py
```

Installer (Inno Setup 6):

```
python tools/package.py fetch-adb --out build/packaging/adb
python tools/package.py stage --build-dir build/windows --headset-parts build/headsets/out --adb build/packaging/adb --out build/packaging/stage
ISCC /DAppVersion=<VERSION> /DStageDir=<full path of build/packaging/stage> /DOutputDir=<folder> installer\LHSync.iss
```

Checks:

```
python tools/run_scenarios.py --sim <lhsync_sim>
python -m unittest discover -s tests/tools
```

## PICO 4 Ultra

The PC build includes the PICO rig parser. Build the APK separately on Windows with Python 3.10+, Unity 2022.3's
AndroidPlayer (OpenJDK, NDK, SDK platform 32 and Build Tools 32.0.0), and a standard Android debug keystore.
Run from the repository root in PowerShell with the headset connected over ADB.

```powershell
$android = "<path to Unity's AndroidPlayer directory>"
python -B headsets/pico4ultra/device/build.py --android $android --out build/pico
& "$android/SDK/platform-tools/adb.exe" install -r build/pico/PicoLHSync-unlimited-debug.apk
```

The debug app uses `io.github.orzkwsk.questlhsync.pico.debug`. Stop capture in any other copy before starting it.
For a signed `PicoLHSync-unlimited.apk` with the existing `io.github.orzkwsk.questlhsync.pico` application ID, supply
`--release-keystore <path>` with alias `picolhsync`. The build prompts for the password unless
`PICOLHSYNC_STORE_PASS` is set. Keep signing keys and device-specific builds (`--recording` or `--pc`) private.

To test alignment offline using a local A9210 recording's calibration and simulated motion and light spots, run

```powershell
python -B headsets/pico4ultra/tests/replay.py build/pico/PicoLHSync-unlimited-debug.apk "<path to offline_data_0.offline>" build/windows/bin/Release/lhsync_replay.exe
```
