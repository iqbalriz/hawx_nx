<div align="center">

<img src="launcher/icon.jpg" alt="Tom Clancy's H.A.W.X" width="160">

# hawx_nx

**Tom Clancy's H.A.W.X for Nintendo Switch**

An unofficial Nintendo Switch native wrapper for the 32-bit Android release of  
**Tom Clancy's H.A.W.X** (Gameloft, 2010).

[![Nintendo Switch](https://img.shields.io/badge/Nintendo_Switch-Homebrew-E60012?style=for-the-badge&logo=nintendoswitch&logoColor=white)](#)
[![Version](https://img.shields.io/badge/Version-0.1.0-4C8BF5?style=for-the-badge)](#)
[![Architecture](https://img.shields.io/badge/AArch32-32--bit_Native-6A1B9A?style=for-the-badge)](#)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)](LICENSE)

</div>

---

## About

`hawx_nx` is a native wrapper that runs the 32-bit ARM Android build of **Tom Clancy's H.A.W.X HD 3.5.0** (`com.gameloft.android.GAND.GloftHAWX.Hawx`) on Nintendo Switch.

It loads the game's original `libhawx.so` (Irrlicht with gameswf menus) and recreates what the game's Java side did: the OpenGL ES 1 context, the activity lifecycle, touch input, the sound player, the intro movie, the data folder, and the answers the game asks of a phone.

Because the Tegra X1 CPU in the Nintendo Switch natively supports 32-bit ARM (AArch32) execution, the game code runs **directly on the hardware at full native speed**, with no CPU emulation.

> [!NOTE]
> **No game code or assets are included in this repository or in the release.**  
> Users must supply their own legitimate copy of the game's APK and data folder.

---

## Features

- **Full Native Performance:** Runs natively on the Switch ARM Cortex-A57 CPU in AArch32 mode, at 60 fps.
- **Hardware-Accelerated Graphics:** OpenGL ES 1 (the game's fixed-function renderer) via `mesa32` (Nouveau). The game is told its display is 800x480 (the phones this build was made for) and lays out its menus and HUD for it; the Switch scales the picture to the screen.
- **Touchscreen & Controller Support:** The game is made for touch (or tilt). Touch works as on mobile; on a controller the left stick is the on-screen flight stick, the right stick sets the speed and changes the weapon in flight (or moves a **virtual cursor** in the menus), and `buttons.txt` puts the controller's buttons on the game's on-screen controls.
- **Sound:** The game's music, radio voices and effects (Ogg Vorbis) played through the Switch's audio output.
- **Intro movie:** The intro (MP4) plays at the start (decoded by FFmpeg, LGPL). Any button or a touch skips it, and `movies = false` in `config.ini` turns it off.
- **SaltyNX overlays:** With [SaltyNX](https://github.com/masagrator/SaltyNX) 0.7 or later installed, the frame rate and resolution show in Status Monitor and its forks: the port writes the frame times that SaltyNX's NX-FPS plugin would. `[overlays] saltynx = false` in `config.ini` turns it off.
- **Saves & HOME menu:** Progress and settings are saved in the game's own folder on the SD card; HOME and sleep pause and resume the game.
- **Atmosphère & Sphaira Integration:** A dedicated launcher NRO registers a HOME menu forwarder icon.

---

## Requirements

### For Players
- A Nintendo Switch running **Atmosphère** custom firmware.
- The [Sphaira](https://github.com/ITotalJustice/sphaira) homebrew menu (Important: you need to install Sphaira's forwarder, otherwise the port won't work — the system would start it as a 64-bit program instead of 32-bit).
- A copy of **Tom Clancy's H.A.W.X HD 3.5.0** for Android (`com.gameloft.android.GAND.GloftHAWX.Hawx`), the APK with `lib/armeabi/libhawx.so` inside. The name of the APK does not matter.
- The game's data folder from an Android device: `gameloft/games/Hawx` (the APK does not contain the levels, graphics and sounds).

---

## Installation Guide

1. Download the latest release from the [Releases](../../releases) tab:
   - `hawx_nx_0.1.0.zip`
2. Copy the `switch/hawx_nx/` folder from the ZIP to the root of your SD card, so you get:
   ```text
   sdmc:/switch/hawx_nx/
   ```
3. Place your APK and your game data inside that folder:
   - `hawx_nx.nro` is already there (from the ZIP).
   - Copy your APK into `sdmc:/switch/hawx_nx/` (the name of the apk does not matter).
   - Copy your phone's `gameloft` folder into `sdmc:/switch/hawx_nx/` (it holds `games/Hawx/`).
4. The final folder structure on your SD card must look like:
   ```text
   sdmc:/switch/hawx_nx/
   ├── hawx_nx.nro
   ├── your-game.apk
   └── gameloft/
       └── games/
           └── Hawx/
               ├── data.bar
               ├── hawx_strings.bar
               ├── HAWXmenu.swf
               ├── HAWXhud.swf
               ├── ...
               ├── m_title.ogg
               ├── sfx_plane_gun.ogg
               ├── ...
               └── intro.mp4
   ```
5. Launch **Sphaira** on your Switch:
   - Navigate to **Homebrew** › **Tom Clancy's H.A.W.X**.
   - Choose **Install Forwarder**.
   - Return to the Switch HOME Menu and launch the game directly from its icon!

The first start unpacks the game's library from the APK (a few seconds, with a progress bar; again only when the APK changes).

---

## Controls

Set the game to **Options › Controls › Virtual Stick** (the default controls below are made for it).

The right stick has two modes. In **flight mode** its up and down set the speed (the gauge on the right of the screen) and its left and right change the weapon. In **cursor mode** it moves an arrow, and **A** taps where the arrow points (the menus). The game starts in cursor mode; pushing the left stick switches to flight mode, **−** or **+** back to cursor mode, and **R3** switches either way.

| Input | Action |
| :--- | :--- |
| **Touchscreen** | Direct touch controls (identical to the mobile version) |
| **Left Stick** | Fly (the on-screen stick: roll and pitch) |
| **Right Stick ↑ / ↓** | Flight mode: faster / slower. Cursor mode: move the cursor |
| **Right Stick ← / →** | Flight mode: previous / next weapon (one per push). Cursor mode: move the cursor |
| **R3** | Switch between flight mode and cursor mode |
| **ZR** | Machine gun |
| **ZL** | Fire the selected weapon (missiles, bombs) |
| **B** | Flares (once the game shows them) |
| **X** | Switch target |
| **Y** | Change the camera view |
| **L / R** | Rudder left / right (the arrows under the plane) |
| **A** | Flight mode: the ">>" button of the tutorial's messages. Cursor mode: tap with the cursor |
| **− (Minus)** | Pause (the pause button, top left) |
| **+ (Plus)** | The phone's Menu key |

### Changing the button places

`buttons.txt` is written to `sdmc:/switch/hawx_nx/` on the first start, every line commented out: they are the defaults above. Each line is `NAME x y` in an 800x480 picture of the screen (scaled to the game's `render_size`): while the button is held, a finger is held there. `NAME` is `A B X Y L R ZL ZR UP DOWN LEFT RIGHT MINUS PLUS`; `JOY x y r` is the left stick on the game's on-screen stick (a finger at `x,y`, pushed up to `r` pixels) and `THR x top bottom` the speed gauge. A negative `x` turns a button off (`MINUS -1 0` makes Minus the phone's Back key). `JOY -1 0` makes the left stick tilt the phone instead, for **Options › Controls › Tilt**.

---

## Configuration

`config.ini` is written to `sdmc:/switch/hawx_nx/` on the first start. Changes apply the next time the game starts.

<details>
<summary>All options</summary>

| Section | Option | Values |
| :--- | :--- | :--- |
| `[game]` | `language` | `en` `fr` `it` `es` `de` `ja`: the phone language the game is told (its own options can change it too) |
| | `movies` | `true` (default): play the intro. `false`: skip it |
| `[overlays]` | `saltynx` | `true` (default): the frame rate for SaltyNX's overlays. `false`: off |
| `[sound]` | `volume` | 0 to 100 |
| `[graphics]` | `render_size` | `800x480` (default), `854x480`, `1024x600`, `1280x720`: the display size the game is given (only 800x480 has been played) |
| `[controls]` | `touch_screen` | `true` / `false` |
| `[display]` | `resolution` | `auto`, `720`, `1080`: the output the picture is scaled to |
| `[performance]` | `boost_cpu_when_loading` | CPU at 1785 MHz until the first picture |
| `[debug]` | `log_input`, `log_sound`, `log_file_access`, `gl_trace`, `log_java_calls`, `gl_selftest`, `boot_log_on_screen` | for bug reports |

</details>

If something goes wrong, `debug.log` and `crash.log` are written next to `config.ini`. For a bug report, turn on `log_input`, `log_sound` or `log_file_access` and send the log.

---

## Not in This Port

Multiplayer (local, Bluetooth and online), Gameloft Live, the "more games" screen and the web browser are switched off: the game's Java side answers as the full game on a phone with no account and no network.

---

## Building from Source

### Prerequisites
- Linux (Ubuntu / Debian / Linux Mint recommended), or Windows with PowerShell
- **Docker**
- Git

> [!IMPORTANT]
> **On Windows, run `git config --global core.autocrlf false` before cloning.** With `autocrlf=true` the runtime's scripts and Makefiles are checked out with CRLF line endings and do not run in the Linux container.

### Build Instructions

1. **Clone the repository with submodules:**
   ```bash
   git clone --recursive https://github.com/iqbalriz/hawx_nx.git
   cd hawx_nx
   ```

2. **Pull the required Docker toolchains:**
   ```bash
   docker pull ghcr.io/vita2hos/devcontainer/vita2hos
   docker pull devkitpro/devkita64
   ```

3. **Set up `libnx32`, `mesa32` and `ffmpeg32`:**
   - Compile `libnx32` next to this folder (the build looks for `../libnx32/prefix`):
     ```bash
     git clone https://github.com/aks796/libnx32.git ../libnx32
     ../libnx32/build.sh
     ```
   - Download the prebuilt `mesa32` release into `portlibs32/`:
     ```bash
     tools/get_portlibs.sh
     ```
     (On Windows: `tools\get_portlibs.ps1`.)
   - Build `ffmpeg32` (the intro; FFmpeg 7.1.1, LGPL, downloaded and checked by its script) and copy its `lib/` and `include/` into `portlibs32/` (all three libraries: `libavformat`, `libavcodec`, `libavutil`):
     ```bash
     git clone https://github.com/aks796/ffmpeg32.git ../ffmpeg32
     ../ffmpeg32/build.sh
     cp -rf ../ffmpeg32/prefix/lib ../ffmpeg32/prefix/include portlibs32/
     ```
     Without it the port builds and runs, but the intro is skipped.

4. **Compile the 32-bit program:**
   ```bash
   ./build.sh
   ```
   (On Windows: `.\build.ps1`.) This makes `hawx_nx.nsp`.

5. **Compile the 64-bit launcher NRO:**
   ```bash
   launcher/build.sh
   ```
   The compiled launcher will be located at `launcher/hawx_nx.nro`.

---

## Credits & Acknowledgments

- **Gameloft & Ubisoft**: Original creators of the game. Tom Clancy's H.A.W.X is a trademark of Ubisoft Entertainment.
- **[aks796](https://github.com/aks796)**: For the [`android32`](https://github.com/aks796/android32) runtime, [`libnx32`](https://github.com/aks796/libnx32), [`mesa32`](https://github.com/aks796/mesa32), and the [`flappybirdsfamily_nx`](https://github.com/aks796/flappybirdsfamily_nx) reference port this family of ports started from.
- **[aks796](https://github.com/aks796)** again, for [`ffmpeg32`](https://github.com/aks796/ffmpeg32) and the movie player of [`pvz_touch_nx`](https://github.com/aks796/pvz_touch_nx) (`pvz_video.c`, MIT), which `hx_video.c` is adapted from.
- **FFmpeg**: The MP4 demuxer and the MPEG-4 and AAC decoders that play the intro (LGPL v2.1+, linked statically; source at ffmpeg.org).
- **[muhilhammau](https://github.com/muhilhammau)**: For the Gameloft ports (`shadow-guardian-nx`, `tintin-nx`, `9mm-nx`, `Backstab-NX`) whose findings helped this one.
- **[masagrator](https://github.com/masagrator)**: For SaltyNX and its NX-FPS shared block, which the overlays read.
- **[StevensND](https://github.com/StevensND)**: For documenting in [`nfsmw-nx`](https://github.com/StevensND/nfsmw-nx) how a homebrew program can feed SaltyNX's overlays; `hx_saltynx.c` follows that description.
- **Andy Nguyen (TheOfficialFloW) & fgsfds**: Dynamic `.so` loader implementations.
- **xerpi**: For `vita2hos`, pioneer of AArch32 native execution on Switch.
- **Switchbrew**: For `libnx` and tools.
- **ITotalJustice**: For Sphaira.
- **Sean Barrett**: For `stb_vorbis` (public domain / MIT).
- **Rich Geldreich**: For `miniz` (MIT), which reads the APK.

---

## License

This project is licensed under the [MIT License](LICENSE).
The game is by Gameloft and Ubisoft. This project is not affiliated with or endorsed by Gameloft, Ubisoft or Nintendo.
