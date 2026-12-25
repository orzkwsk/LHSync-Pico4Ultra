# PicoLHSync Unlimited

**Experimental APK for testing other PICO models and firmware with [LHSync 2.0](https://github.com/LHSync/LHSync).**
Download `PicoLHSync-unlimited.apk` from the [Unlimited prerelease](https://github.com/orzkwsk/LHSync-Pico4Ultra/releases)
and the Windows x64 driver ZIP from the matching stable release (same version without `-unlimited`).

LHSync moves lighthouse-tracked trackers and controllers into the tracking space of a camera-tracked headset. A
program on the headset (the headset part) reports the light spots its tracking cameras see; the SteamVR driver on the
PC finds the base stations among them and aligns lighthouse space to the headset.

![LHSync's Status tab: aligned, two base stations seen](docs/app.png)

## Install

### PICO Unlimited

Unlimited accepts other models but still expects the PICO 4 Ultra (A9210) camera interface, four-camera layout
and calibration format. Capture may fail, the helper may crash, or tracking may be inaccurate.
Enable USB debugging and make sure the headset can reach its own ADB service at `127.0.0.1:5555`.
Root and Magisk are not required.

1. Close SteamVR. Disable any older QuestLHSync or LHSync driver and other space correction tools.
   Extract the ZIP to a permanent folder. From SteamVR's `bin\win64` directory in PowerShell, run
   `.\vrpathreg.exe adddriver "C:\path\to\LHSync\lhsync"` with the full path to the folder containing
   `driver.vrdrivermanifest`. Register it only once.
2. Stop any active capture and run `adb install -r PicoLHSync-unlimited.apk`. The signed standard and Unlimited
   APKs share the same app ID and signing key. Installing one replaces the other and keeps app data.
   Skip the **Modules** step for this headset. Open PicoLHSync Unlimited, enter the PC's IPv4
   address and tap **カメラ取得を開始**. Confirm initial calibration and allow local ADB access when prompted.
3. Start PCVR streaming and SteamVR. Hold a Lighthouse controller or wear a tracker and look between two base
   stations while moving your head. Check for **Aligned** on the Status tab.

First calibration temporarily records about four seconds of camera images under `/sdcard/maps`. It stops if the
folder already exists. The app removes its recording on success. Check for leftover files after an interruption.
Unlimited keeps its own calibration per model and firmware build.

The driver sees the PICO 4 Ultra profile for compatibility. Run `adb logcat -s PicoLHSync` to check the actual
model, firmware and head origin. If `config_head.txt` is missing or invalid, the app uses built-in offsets for
PICO 4 Ultra, PICO 4, Neo 3 and G3. On unknown devices, `source=zero` means that capture is being tested with
a zero head origin. Positions can be offset even when the driver shows **Aligned**.

Use a trusted network. Only the configured PC address can discover or connect to PicoLHSync. Images stay on
the headset. Calibration, a calibration-derived ID, firmware, light spots and timestamps travel in plaintext.
Capture pauses on disconnect. Tap **停止** in the app or notification to stop listening.

### Windows

1. Run `LHSync-Setup.exe` with SteamVR closed. It installs to `%LOCALAPPDATA%\Programs\LHSync` without
   administrator rights and registers the driver with SteamVR.
2. For Quest and Steam Frame, install the headset part on the **Modules** tab.
3. Start SteamVR and look at each base station.

### Linux

1. Run `LHSync-x86_64.AppImage`.
2. On the **Modules** tab, install the **SteamVR driver**, or turn on **Run with WiVRn and Monado**
   ([Monado and WiVRn](#monado-and-wivrn)). The two rows are there once SteamVR has started once, or while WiVRn or
   Monado is the active OpenXR runtime.
3. For Quest and Steam Frame, install the headset part from the same tab.

To update, run the new AppImage and press **Update** on the **Modules** tab.

### Steam Frame: install script

In the headset's terminal, as its user:

```sh
curl -fsSL https://github.com/LHSync/LHSync/releases/latest/download/LHSync-frame-install.sh | bash
```

`LHSync-frame-installer.flatpak` from the release does the same. **Update** on the Modules tab installs the latest
release on a connected Steam Frame. SteamVR on the headset loads it when it restarts.

## Requirements

- Windows 10 or 11, x64, or Linux, x86_64. SteamVR started once; with Monado or WiVRn, SteamVR installed.
- A headset from the list below. Quest: Magisk, and adb over USB or the network for the install.
- PC and headset on one network.
- At least 2 base stations.

## Support

- **Headsets:** PICO 4 Ultra (A9210), Steam Frame, Quest Pro, Quest 3, Quest 3S and Quest 2.
- **PC:** SteamVR on Windows; SteamVR, Monado or WiVRn on Linux.
- **Base stations:** 2.0, 1.0, or the OpenHouse room.

A lighthouse-tracked headset is not supported: LHSync stays off.

## Monado and WiVRn

LHSync starts with the base station driver and quits 30 seconds after the VR runtime is gone. Set it up once:

1. Install SteamVR. It doesn't have to run.
2. Turn on **Run with WiVRn and Monado** in LHSync.
3. Log out and in: the session reads `STEAMVR_PATH` at login.
4. In WiVRn, turn on the SteamVR Lighthouse driver.

WiVRn and Monado both load the base station driver from SteamVR's folder, or from the folder in `STEAMVR_PATH`. LHSync
sets `STEAMVR_PATH` to its own folder, `~/.local/share/LHSync/steamvr`. Everything in there links to SteamVR except the
base station driver. LHSync's version of that file starts LHSync and then loads the driver you have installed.
SteamVR's own files don't change.

Turn the setting off before you delete LHSync by hand. WiVRn's Flatpak has no SteamVR Lighthouse support.

Both base station drivers work:

- **Valve's driver** needs Valve's receivers. LHSync's driver file notes which receiver each device is on. The devices'
  calibration comes from SteamVR's config folder.
- **openhouse** reports each device's receiver through its local telemetry (`LH_TELEMETRY_PORT`, 36840). The
  calibration comes from SteamVR's config folder, or from `~/.config/lh/preinit/<serial>.json`, where `lhtool configs`
  puts it. Without a calibration LHSync still aligns, but it can't level from the accelerometers.

## States

| State | What to do |
|---|---|
| **Looking for the headset** | Wake the headset; put PC and headset on one network. |
| **No camera frames** | Put the headset on. |
| **No base stations** | Switch on the base stations and a controller or tracker. |
| **Base stations settling** | Move a controller around the room. |
| **Finding the base stations** | Look at each base station and move around. |
| **Aligned** | Nothing. |

**Realign** drops the alignment and searches again. **Save report** on the Status tab writes the last 10 minutes,
the log and the settings to a zip file in `%LOCALAPPDATA%\LHSync\reports` (Linux: `~/.local/share/LHSync/reports`).

## Controller relay

Off by default. On a Steam Frame it shows the PC's lighthouse controllers that report a hand (Index controllers) in the
SteamVR on the headset: they point at its dashboard, click, scroll and open it with the system button.

1. On the **Settings** tab, switch on **Use lighthouse controllers in the headset's dashboard**. The row is there
   while a Steam Frame with this version's headset part is connected.
2. On the **Modules** tab, run **Install over SSH**. It stores this PC's relay key on the headset.
3. Restart SteamVR on the PC.

The headset takes controllers only from the PC whose relay key it holds. The lines are not encrypted. The key stays
on the headset until `~/.local/share/lhsync/relay.key` is deleted or the headset part is uninstalled.

## Network

LHSync uses UDP 47281 (discovery) and TCP 47280 (link) on the local network, and one update check to GitHub per start
(switchable in Settings). The Steam Frame's headset part contacts GitHub only on **Update**. It sends no
telemetry.

## Uninstall

Windows ZIP: close SteamVR, run `.\vrpathreg.exe removedriver "C:\path\to\LHSync\lhsync"` with the registered path
and delete the extracted folder. Windows installer: uninstall `LHSync` in Installed apps.
Linux: on the **Modules** tab, uninstall the SteamVR driver and turn
off **Run with WiVRn and Monado**, then delete the AppImage. On PICO, uninstall PicoLHSync from the headset.
On a Quest, remove the module `lhsync` in Magisk. On a Steam Frame, run `sh ~/.local/share/lhsync/uninstall.sh`.

## Building

[docs/building.md](docs/building.md). Writing a headset part: [docs/headset-part.md](docs/headset-part.md).

## License

MIT, copyright 2026 CreoleVR: [LICENSE](LICENSE). Third-party components: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
