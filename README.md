<div align="center">
  <img src="assets/ps2vc-hero.png" alt="PS2VC — PlayStation 2 Video Converter" width="96%" />
  <h1>PS2VC</h1>
  <h3>Modern videos. Old-school hardware.</h3>
  <p><strong>Convert your videos into PlayStation 2-friendly AVI files.</strong><br />Batch conversion · Practical presets · Windows and Linux</p>

  <p>
    <a href="https://github.com/bynerixx/ps2vc/releases/tag/v1.0.0-beta"><img src="https://img.shields.io/badge/version-v1.0.0--beta-1677d2?style=for-the-badge" alt="Version v1.0.0 beta" /></a>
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
    <a href="#downloads">Downloads</a> ·
    <a href="#output-profile">Output profile</a> ·
    <a href="#build-from-source">Build</a>
  </p>
</div>

---

<a id="overview"></a>
<h2><img src="assets/icons/ps2-console.png" width="30" height="30" align="middle" alt="" /> Overview</h2>

**PS2VC** is a lightweight desktop video converter for **Windows and Linux**. It converts supported video files into AVI files intended for playback on a PlayStation 2 through compatible homebrew media players such as **SMS (Simple Media System)**.

Choose your videos, select a profile, set the quality, and convert. PS2VC manages the batch queue and creates new output files without replacing your original videos.

<div align="center">
  <table>
    <tr>
      <td align="center" width="25%">
        <img src="assets/icons/video-files.png" width="48" alt="" /><br />
        <strong>Batch queue</strong><br /><sub>Multiple videos</sub>
      </td>
      <td align="center" width="25%">
        <img src="assets/icons/filmstrip.png" width="48" alt="" /><br />
        <strong>PS2-targeted AVI</strong><br /><sub>MPEG-4 · MP3</sub>
      </td>
      <td align="center" width="25%">
        <img src="assets/icons/settings-sliders.png" width="48" alt="" /><br />
        <strong>Practical presets</strong><br /><sub>NTSC · PAL · Light</sub>
      </td>
      <td align="center" width="25%">
        <img src="assets/icons/desktop.png" width="48" alt="" /><br />
        <strong>Desktop app</strong><br /><sub>Windows · Linux</sub>
      </td>
    </tr>
  </table>
</div>

<a id="features"></a>
<h2><img src="assets/icons/quality-gauge.png" width="30" height="30" align="middle" alt="" /> Features</h2>

| | Feature | Details |
|:--:|---|---|
| <img src="assets/icons/video-files.png" width="34" alt="" /> | **Batch conversion** | Add several videos and process them in one run. |
| <img src="assets/icons/filmstrip.png" width="34" alt="" /> | **PS2-oriented AVI** | MPEG-4 video with the `XVID` FourCC tag, plus MP3 stereo audio. |
| <img src="assets/icons/aspect-frame.png" width="34" alt="" /> | **Resolution presets** | NTSC 640×480, PAL 720×576, and Light 512×384. |
| <img src="assets/icons/settings-sliders.png" width="34" alt="" /> | **Custom dimensions** | Even width and height values within the supported ranges. |
| <img src="assets/icons/quality-gauge.png" width="34" alt="" /> | **Quality control** | Choose 1000, 1500, or 2000 kbps video bitrate. |
| <img src="assets/icons/convert-arrows.png" width="34" alt="" /> | **Aspect-ratio handling** | Fits the picture and pads the frame instead of stretching it. |
| <img src="assets/icons/progress-bar.png" width="34" alt="" /> | **Progress feedback** | Follow conversion progress while files are processed. |
| <img src="assets/icons/cancel.png" width="34" alt="" /> | **Cancel control** | Stop an active conversion batch. |
| <img src="assets/icons/batch-queue.png" width="34" alt="" /> | **Queue management** | Clear the list or right-click an item to remove it. |
| <img src="assets/icons/safe-output.png" width="34" alt="" /> | **Non-destructive output** | Keeps source files and avoids overwriting existing converted files. |

**Input formats:** `.mp4`, `.m4v`, and `.mkv`.

<a id="workflow"></a>
<h2><img src="assets/icons/convert-arrows.png" width="30" height="30" align="middle" alt="" /> Workflow</h2>

<div align="center">
  <img src="assets/ps2vc-workflow.png" alt="Video files flow through PS2VC and onward to a PlayStation 2 and CRT television" width="100%" />
  <p><sub>VIDEO LIBRARY / PS2VC / PLAYSTATION 2</sub></p>
</div>

<div align="center">
  <table>
    <tr>
      <td align="center" width="20%"><img src="assets/icons/video-files.png" width="42" alt="" /><br /><strong>01 · Add</strong><br /><sub>Select videos</sub></td>
      <td align="center" width="20%"><img src="assets/icons/aspect-frame.png" width="42" alt="" /><br /><strong>02 · Choose</strong><br /><sub>Pick a preset</sub></td>
      <td align="center" width="20%"><img src="assets/icons/settings-sliders.png" width="42" alt="" /><br /><strong>03 · Tune</strong><br /><sub>Set quality</sub></td>
      <td align="center" width="20%"><img src="assets/icons/convert-arrows.png" width="42" alt="" /><br /><strong>04 · Convert</strong><br /><sub>Track progress</sub></td>
      <td align="center" width="20%"><img src="assets/icons/crt-playback.png" width="42" alt="" /><br /><strong>05 · Play</strong><br /><sub>Use PS2 media player</sub></td>
    </tr>
  </table>
</div>

<a id="output-profile"></a>
<h2><img src="assets/icons/aspect-frame.png" width="30" height="30" align="middle" alt="" /> Output profile</h2>

### Built-in presets

| Preset | Output size | Frame-rate behavior |
|---|---:|---|
| **NTSC · Recommended** | `640 × 480` | Caps higher frame rates at `29.97 fps` |
| **PAL** | `720 × 576` | Caps higher frame rates at `25 fps` |
| **Light** | `512 × 384` | Caps higher frame rates at `29.97 fps` |
| **Custom** | Even dimensions: `160–720 × 128–576` | `25 fps` when height is above 480; otherwise `29.97 fps` cap |

The converter does not increase a source video's frame rate when it is already below the selected target.

### Encoding details

| Property | Output |
|---|---|
| Container | AVI |
| Video codec | MPEG-4 (`XVID` FourCC tag) |
| Pixel format | `yuv420p` |
| Video bitrate | `1000` / `1500` / `2000 kbps` |
| Audio codec | MP3 · `128 kbps` · `48 kHz` · Stereo |
| Output filename | `<original-name>_ps2.avi` |

If an output filename already exists, PS2VC adds a number rather than replacing it, for example `clip_ps2_2.avi`.

<a id="downloads"></a>
<h2><img src="assets/icons/download.png" width="30" height="30" align="middle" alt="" /> Downloads</h2>

<blockquote>
  <strong>Current release: v1.0.0-beta</strong><br />
  This is a pre-release build. Read the release notes and report compatibility issues before relying on it for a large video library.
</blockquote>

<div align="center">
  <p>
    <a href="https://github.com/bynerixx/ps2vc/releases/download/v1.0.0-beta/ps2vc-windows-x86_64-v1.0.0.zip"><img src="https://img.shields.io/badge/Download-Windows-1677d2?style=for-the-badge&logo=windows&logoColor=white" alt="Download Windows build" /></a>
    <a href="https://github.com/bynerixx/ps2vc/releases/download/v1.0.0-beta/ps2vc-linux-x86_64-v1.0.0.tar.gz"><img src="https://img.shields.io/badge/Download-Linux-20242d?style=for-the-badge&logo=linux&logoColor=white" alt="Download Linux build" /></a>
  </p>
  <p><a href="https://github.com/bynerixx/ps2vc/releases/tag/v1.0.0-beta">View release details and all assets</a></p>
</div>

### Windows

1. Download and extract `ps2vc-windows-x86_64-v1.0.0.zip`.
2. Keep `ps2vc.exe`, `ffmpeg.exe`, and `ffprobe.exe` together in the same folder.
3. Run `ps2vc.exe`.

### Linux · Ubuntu / Debian

The Linux release needs the FLTK 1.3 runtime library. On Debian 13 and Ubuntu 24.04, install it with:

```bash
sudo apt update
sudo apt install libfltk1.3t64
```

Extract the Linux archive, keep `ps2vc`, `ffmpeg`, and `ffprobe` together, then run:

```bash
chmod +x ps2vc ffmpeg ffprobe
./ps2vc
```

### First conversion

1. Click **Add videos…** and select one or more `.mp4`, `.m4v`, or `.mkv` files.
2. Choose a resolution preset, or select **Custom**.
3. Select **Small**, **Normal**, or **High** quality.
4. Click **Convert** and follow the progress bar.
5. Find the new AVI files beside the source videos.

<a id="playing-on-ps2"></a>
<h2><img src="assets/icons/crt-playback.png" width="30" height="30" align="middle" alt="" /> Playing videos on a PS2</h2>

PS2VC creates the video files; it is **not** a media player for the console. Use compatible PS2 homebrew media software such as **SMS (Simple Media System)**.

A common USB workflow:

1. Prepare a USB drive using a filesystem and layout supported by your PS2 setup.
2. Copy the converted `_ps2.avi` files to the drive.
3. Connect it to the console.
4. Open the files using your compatible homebrew media player.

Compatibility can vary by player, storage setup, video source, and encoding settings. Test a short clip before converting a large library.

<a id="build-from-source"></a>
<h2><img src="assets/icons/terminal.png" width="30" height="30" align="middle" alt="" /> Build from source</h2>

The Makefile builds **Linux and Windows targets from Linux**. The Windows target uses MinGW-w64 and builds FLTK 1.3.11 from source.

### 1. Install build dependencies

On Debian or Ubuntu:

```bash
sudo apt update
sudo apt install g++ make cmake git curl unzip xz-utils libfltk1.3-dev mingw-w64
```

### 2. Build

```bash
make            # Linux + Windows
make linux      # Linux only
make windows    # Windows only
```

The first build needs an internet connection to download FFmpeg. The Windows build also clones and builds FLTK 1.3.11 for the MinGW-w64 target.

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

<a id="built-with"></a>
<h2><img src="assets/icons/code-tools.png" width="30" height="30" align="middle" alt="" /> Built with</h2>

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

<a id="issues-and-contributions"></a>
<h2><img src="assets/icons/batch-queue.png" width="30" height="30" align="middle" alt="" /> Issues and contributions</h2>

Found a bug, have a playback result to share, or want to improve PS2VC?

- **Bug reports:** [Open an issue](https://github.com/bynerixx/ps2vc/issues/new)
- **Ideas and feature requests:** [Open an issue](https://github.com/bynerixx/ps2vc/issues/new)

<a id="license"></a>
<h2><img src="assets/icons/safe-output.png" width="30" height="30" align="middle" alt="" /> License and credits</h2>

PS2VC's source code is distributed under the **MIT License**. See [`LICENSE`](LICENSE).

- [FFmpeg](https://ffmpeg.org/) — media processing.
- [BtbN FFmpeg Builds](https://github.com/BtbN/FFmpeg-Builds) — prebuilt FFmpeg binaries used by the Makefile.
- [FLTK](https://www.fltk.org/) — Fast Light Toolkit.
- Custom PS2VC icon illustrations — generated for this project's retro halftone visual identity.

The FFmpeg binaries included in build outputs are separately licensed under **GPL v3**; the corresponding `FFMPEG-LICENSE.txt` is generated alongside them. FFmpeg is not relicensed under the project's MIT License.

PlayStation and PS2 are trademarks of Sony Interactive Entertainment. PS2VC is an independent community project and is **not affiliated with, endorsed by, or sponsored by Sony**.

<div align="center">
  <img src="assets/ps2vc-brand-art.png" alt="PS2VC retro PlayStation and filmstrip mark" width="88%" />
  <p><sub>KEEP THE OLD HARDWARE PLAYING.</sub></p>
</div>
