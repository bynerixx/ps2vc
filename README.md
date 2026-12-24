<div align="center">
  <img src="assets/ps2vc-hero.png" alt="PS2VC — PlayStation 2 Video Converter" width="96%" />
  <h1>PS2VC</h1>
  <h3>Modern videos. Old-school hardware.</h3>
  <p><strong>Convert your videos into PlayStation 2-friendly AVI files.</strong><br />Batch conversion · Practical presets · Windows and Linux</p>

  <p>
    <a href="https://github.com/bynerixx/ps2vc/stargazers"><img src="https://img.shields.io/github/stars/bynerixx/ps2vc?style=for-the-badge&logo=github&logoColor=white&color=20242d" alt="GitHub stars" /></a>
    <a href="https://github.com/bynerixx/ps2vc/blob/main/LICENSE"><img src="https://img.shields.io/github/license/bynerixx/ps2vc?style=for-the-badge&label=license&color=e8dfc9" alt="MIT license" /></a>
    <img src="https://img.shields.io/badge/Windows-supported-1677d2?style=for-the-badge&logo=windows&logoColor=white" alt="Windows supported" />
    <img src="https://img.shields.io/badge/Linux-supported-20242d?style=for-the-badge&logo=linux&logoColor=white" alt="Linux supported" />
    <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++17" />
  </p>

  <p>
    <a href="#overview">Overview</a> ·
    <a href="#features">Features</a> ·
    <a href="#workflow">Workflow</a> ·
    <a href="#output-profile">Output profile</a> ·
    <a href="#get-started">Get started</a> ·
    <a href="#build-from-source">Build</a>
  </p>
</div>

---

## <img src="https://api.iconify.design/tabler/device-gamepad-2.svg?color=%231677d2" width="24" height="24" align="absmiddle" alt="" /> Overview

**PS2VC** is a lightweight desktop video converter for **Windows and Linux**. It converts supported video files into AVI files intended for playback on a PlayStation 2 through compatible homebrew media players such as **SMS (Simple Media System)**.

Choose your videos, select a profile, set the quality, and convert. PS2VC manages the batch queue and creates new output files without replacing your original videos.

<div align="center">
  <table>
    <tr>
      <td align="center" width="25%">
        <img src="https://api.iconify.design/tabler/folder-video.svg?color=%231677d2" width="34" height="34" alt="Video queue" />
        <br /><strong>Batch queue</strong><br /><sub>Multiple videos</sub>
      </td>
      <td align="center" width="25%">
        <img src="https://api.iconify.design/tabler/device-gamepad-2.svg?color=%231677d2" width="34" height="34" alt="PlayStation 2" />
        <br /><strong>PS2 target</strong><br /><sub>AVI · MPEG-4 · MP3</sub>
      </td>
      <td align="center" width="25%">
        <img src="https://api.iconify.design/tabler/sliders.svg?color=%231677d2" width="34" height="34" alt="Presets" />
        <br /><strong>Presets</strong><br /><sub>NTSC · PAL · Light</sub>
      </td>
      <td align="center" width="25%">
        <img src="https://api.iconify.design/tabler/device-desktop.svg?color=%231677d2" width="34" height="34" alt="Desktop app" />
        <br /><strong>Desktop app</strong><br /><sub>Windows · Linux</sub>
      </td>
    </tr>
  </table>
</div>

## <img src="https://api.iconify.design/tabler/sparkles.svg?color=%231677d2" width="24" height="24" align="absmiddle" alt="" /> Features

| Icon | Feature | What it does |
|:---:|---|---|
| <img src="https://api.iconify.design/tabler/folder-video.svg?color=%231677d2" width="25" height="25" alt="Queue" /> | **Batch conversion** | Add several videos and process them in one run. |
| <img src="https://api.iconify.design/tabler/file-video.svg?color=%231677d2" width="25" height="25" alt="AVI" /> | **PS2-oriented AVI** | MPEG-4 video with the `XVID` FourCC tag, plus MP3 stereo audio. |
| <img src="https://api.iconify.design/tabler/aspect-ratio.svg?color=%231677d2" width="25" height="25" alt="Resolution" /> | **Resolution presets** | NTSC 640×480, PAL 720×576, and Light 512×384. |
| <img src="https://api.iconify.design/tabler/ruler-measure.svg?color=%231677d2" width="25" height="25" alt="Dimensions" /> | **Custom dimensions** | Set even width and height values within the supported range. |
| <img src="https://api.iconify.design/tabler/adjustments-horizontal.svg?color=%231677d2" width="25" height="25" alt="Quality" /> | **Quality control** | Select 1000, 1500, or 2000 kbps video bitrate. |
| <img src="https://api.iconify.design/tabler/crop.svg?color=%231677d2" width="25" height="25" alt="Aspect ratio" /> | **Aspect-ratio handling** | Fits the picture and pads the frame instead of stretching it. |
| <img src="https://api.iconify.design/tabler/progress.svg?color=%231677d2" width="25" height="25" alt="Progress" /> | **Progress feedback** | Follow conversion progress while files are processed. |
| <img src="https://api.iconify.design/tabler/player-stop.svg?color=%231677d2" width="25" height="25" alt="Cancel" /> | **Cancel control** | Stop an active conversion batch. |
| <img src="https://api.iconify.design/tabler/list-x.svg?color=%231677d2" width="25" height="25" alt="Queue management" /> | **Queue management** | Clear the list or right-click an item to remove it. |
| <img src="https://api.iconify.design/tabler/shield-check.svg?color=%231677d2" width="25" height="25" alt="Safe output" /> | **Non-destructive output** | Keeps the source file and avoids overwriting existing converted files. |

**Input formats:** `.mp4`, `.MP4`, `.m4v`, `.mkv`.

## <img src="https://api.iconify.design/tabler/arrows-right-left.svg?color=%231677d2" width="24" height="24" align="absmiddle" alt="" /> Workflow

<div align="center">
  <img src="assets/ps2vc-workflow.png" alt="Video files flow through PS2VC and onward to a PlayStation 2 and CRT television" width="100%" />
  <p><sub>YOUR VIDEO LIBRARY / PS2VC / YOUR PLAYSTATION 2 SETUP</sub></p>
</div>

<div align="center">
  <table>
    <tr>
      <td align="center" width="20%">
        <img src="https://api.iconify.design/tabler/folder-plus.svg?color=%231677d2" width="30" height="30" alt="Add" />
        <br /><strong>01 · Add</strong><br /><sub>Select video files</sub>
      </td>
      <td align="center" width="20%">
        <img src="https://api.iconify.design/tabler/aspect-ratio.svg?color=%231677d2" width="30" height="30" alt="Choose" />
        <br /><strong>02 · Choose</strong><br /><sub>Pick a resolution</sub>
      </td>
      <td align="center" width="20%">
        <img src="https://api.iconify.design/tabler/adjustments.svg?color=%231677d2" width="30" height="30" alt="Tune" />
        <br /><strong>03 · Tune</strong><br /><sub>Select quality</sub>
      </td>
      <td align="center" width="20%">
        <img src="https://api.iconify.design/tabler/settings.svg?color=%231677d2" width="30" height="30" alt="Convert" />
        <br /><strong>04 · Convert</strong><br /><sub>Track progress</sub>
      </td>
      <td align="center" width="20%">
        <img src="https://api.iconify.design/tabler/device-tv.svg?color=%231677d2" width="30" height="30" alt="Play" />
        <br /><strong>05 · Play</strong><br /><sub>Use a PS2 media player</sub>
      </td>
    </tr>
  </table>
</div>

## <img src="https://api.iconify.design/tabler/settings-2.svg?color=%231677d2" width="24" height="24" align="absmiddle" alt="" /> Output profile

### Built-in presets

| Preset | Output dimensions | Frame-rate target |
|---|---:|---:|
| **NTSC · Recommended** | `640 × 480` | `29.97 fps` |
| **PAL** | `720 × 576` | `25 fps` |
| **Light** | `512 × 384` | `29.97 fps` |
| **Custom** | Even dimensions: `160–720 × 128–576` | Selected from output height |

### Encoding details

| Setting | Output |
|---|---|
| Container | AVI |
| Video codec | MPEG-4 (`XVID` tag) |
| Pixel format | `yuv420p` |
| Video bitrate | `1000` / `1500` / `2000` kbps |
| Audio codec | MP3 · `128 kbps` · `48 kHz` · Stereo |

> **Playback tip:** If a video stutters, try the **Light · 512×384** preset with **1000 kbps** quality. Playback compatibility also depends on the media player and the source video.

## <img src="https://api.iconify.design/tabler/download.svg?color=%231677d2" width="24" height="24" align="absmiddle" alt="" /> Get started

### Download a release

When a packaged version is published, it will be available on the **[GitHub Releases page](https://github.com/bynerixx/ps2vc/releases)**.

> No packaged release is currently published. Use the build instructions below to compile PS2VC from source.

### Windows

1. Download and extract the Windows package when a release is available.
2. Keep `ps2vc.exe`, `ffmpeg.exe`, and `ffprobe.exe` in the same folder.
3. Run `ps2vc.exe`.

### Linux · Ubuntu / Debian

Install FLTK runtime libraries:

```bash
sudo apt install libfltk1.3
```

Keep `ps2vc`, `ffmpeg`, and `ffprobe` together, then run:

```bash
chmod +x ps2vc ffmpeg ffprobe
./ps2vc
```

### First conversion

1. Click **Add videos…** and select one or more supported files.
2. Choose a resolution preset — or select **Custom**.
3. Select **Small**, **Normal**, or **High** quality.
4. Click **Convert** and follow the progress bar.
5. Find the new AVI files beside the source videos.

Example output names:

```text
my-video.mp4       -> my-video_ps2.avi
my-video_ps2.avi   already exists -> my-video_ps2_2.avi
```

## <img src="https://api.iconify.design/tabler/device-gamepad-2.svg?color=%231677d2" width="24" height="24" align="absmiddle" alt="" /> Playing videos on a PS2

PS2VC creates the video files; it is **not** a media player for the console. Use compatible PS2 homebrew media software such as **SMS (Simple Media System)**.

A common USB workflow:

1. Prepare a USB drive using a filesystem and layout supported by your PS2 setup.
2. Copy the converted `_ps2.avi` files to the drive.
3. Connect it to the console.
4. Open the files using your compatible homebrew media player.

<sub>Compatibility can vary by player, storage setup, video source, and encoding settings. Test a short clip before converting a large library.</sub>

## <img src="https://api.iconify.design/tabler/terminal-2.svg?color=%231677d2" width="24" height="24" align="absmiddle" alt="" /> Build from source

PS2VC's Makefile can build **Linux and Windows targets from Linux**. The Windows target uses the MinGW-w64 cross-compiler.

### 1. Install dependencies

On Ubuntu or Debian:

```bash
sudo apt update
sudo apt install g++ make cmake git curl unzip xz-utils libfltk1.3-dev mingw-w64
```

### 2. Build the application

```bash
make            # Linux + Windows
make linux      # Linux only
make windows    # Windows only
```

The first build needs an internet connection to download FFmpeg. The Windows build also downloads and builds FLTK 1.3.11 for the MinGW-w64 target.

### 3. Run the Linux build

```bash
./dist/linux/ps2vc
```

The Windows executable is created here:

```text
dist/windows/ps2vc.exe
```

### Build output layout

```text
dist/
├── linux/
│   ├── ps2vc
│   ├── ffmpeg
│   ├── ffprobe
│   └── FFMPEG-LICENSE.txt
└── windows/
    ├── ps2vc.exe
    ├── ffmpeg.exe
    ├── ffprobe.exe
    └── FFMPEG-LICENSE.txt
```

### Clean build files

```bash
make clean       # Remove dist/
make distclean   # Remove dist/ and downloaded dependencies
```

## <img src="https://api.iconify.design/tabler/code.svg?color=%231677d2" width="24" height="24" align="absmiddle" alt="" /> Built with

<div align="center">
  <p>
    <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++17" />
    <img src="https://img.shields.io/badge/FLTK-GUI-303030?style=for-the-badge" alt="FLTK" />
    <img src="https://img.shields.io/badge/FFmpeg-Media%20engine-007808?style=for-the-badge&logo=ffmpeg&logoColor=white" alt="FFmpeg" />
    <img src="https://img.shields.io/badge/Make-Build-6D9E3F?style=for-the-badge&logo=gnu&logoColor=white" alt="GNU Make" />
  </p>
</div>

| Tool | Purpose |
|---|---|
| **C++17** | Application logic and conversion workflow |
| **FLTK** | Desktop user interface |
| **FFmpeg / ffprobe** | Media probing, video encoding, and audio encoding |
| **GNU Make** | Build targets and dependency steps |
| **MinGW-w64** | Windows cross-compilation from Linux |

## <img src="https://api.iconify.design/tabler/messages.svg?color=%231677d2" width="24" height="24" align="absmiddle" alt="" /> Issues and contributions

Found a bug, have a playback result to share, or want to improve PS2VC?

- **Bug reports:** [Open an issue](https://github.com/bynerixx/ps2vc/issues/new)
- **Ideas:** [Open an issue](https://github.com/bynerixx/ps2vc/issues/new)

## <img src="https://api.iconify.design/tabler/license.svg?color=%231677d2" width="24" height="24" align="absmiddle" alt="" /> License and credits

PS2VC's source code is distributed under the **MIT License**. See [`LICENSE`](LICENSE).

- [FFmpeg](https://ffmpeg.org/) — media processing.
- [BtbN FFmpeg Builds](https://github.com/BtbN/FFmpeg-Builds) — prebuilt FFmpeg binaries used by the Makefile.
- [FLTK](https://www.fltk.org/) — Fast Light Toolkit.
- [Tabler Icons](https://tabler.io/icons) — interface icons, distributed under the MIT License and served through [Iconify](https://iconify.design/).

The FFmpeg binaries included in build outputs are separately licensed under **GPL v3**; the corresponding `FFMPEG-LICENSE.txt` is generated alongside them. FFmpeg is not relicensed under the project's MIT License.

PlayStation and PS2 are trademarks of Sony Interactive Entertainment. PS2VC is an independent community project and is **not affiliated with, endorsed by, or sponsored by Sony**.

<div align="center">
  <sub>KEEP THE OLD HARDWARE PLAYING.</sub>
</div>
