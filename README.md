<div align="center">
  <img src="assets/ps2vc-hero.png" alt="PS2VC — PlayStation 2 video conversion" width="94%" />

  <h1>PS2VC</h1>
  <p><strong>Modern videos. Old-school hardware.</strong></p>
  <p>Turn everyday video files into PS2-friendly AVI —<br />with batch conversion, practical presets, and a simple desktop interface.</p>

  <p>
    <a href="https://github.com/bynerixx/ps2vc/stargazers"><img src="https://img.shields.io/github/stars/bynerixx/ps2vc?style=flat-square&color=1677d2" alt="GitHub stars" /></a>
    <a href="https://github.com/bynerixx/ps2vc/blob/main/LICENSE"><img src="https://img.shields.io/github/license/bynerixx/ps2vc?style=flat-square&color=e8dfc9&label=license" alt="MIT license" /></a>
    <img src="https://img.shields.io/badge/platform-Windows%20%7C%20Linux-20242d?style=flat-square" alt="Windows and Linux" />
    <img src="https://img.shields.io/badge/C%2B%2B-17-1677d2?style=flat-square" alt="C++17" />
    <a href="https://github.com/bynerixx/ps2vc/commits/main"><img src="https://img.shields.io/github/last-commit/bynerixx/ps2vc?style=flat-square&color=20242d" alt="Last commit" /></a>
  </p>

  <p>
    <a href="#features">Features</a> ·
    <a href="#the-workflow">Workflow</a> ·
    <a href="#output-profile">Output profile</a> ·
    <a href="#build-from-source">Build</a> ·
    <a href="#playing-on-a-ps2">PS2 playback</a>
  </p>
</div>

---

## A little bridge between eras

PS2VC is a lightweight desktop converter for **Windows and Linux**. It takes supported modern video files and converts them into **AVI files using MPEG-4 video with the Xvid FourCC and MP3 stereo audio**, targeting compatible PlayStation 2 homebrew media players such as **SMS (Simple Media System)**.

No complicated command-line recipes. Add your videos, pick a profile, choose the quality, and let PS2VC handle the conversion queue.

## Features

| | Feature | What it does |
|:--:|---|---|
| `01` | **Batch queue** | Add multiple videos and process them in one run. |
| `02` | **PS2-oriented AVI** | Creates AVI files with MPEG-4/Xvid-tagged video and MP3 audio. |
| `03` | **Ready-made profiles** | NTSC, PAL, and a lighter 512×384 preset. |
| `04` | **Custom dimensions** | Set even dimensions within the supported 160–720 × 128–576 range. |
| `05` | **Quality choices** | Pick 1000, 1500, or 2000 kbps video bitrate. |
| `06` | **Aspect-ratio handling** | Fits the picture and pads the frame instead of simply stretching it. |
| `07` | **Progress and cancel** | Follow conversion progress and cancel a running batch. |
| `08` | **Safer file naming** | Keeps the source untouched and avoids overwriting an existing output. |

**Accepted input extensions:** `.mp4`, `.m4v`, and `.mkv`.

## The workflow

<div align="center">
  <img src="assets/ps2vc-workflow.png" alt="Video files pass through PS2VC and become playable media for a PlayStation 2 setup" width="100%" />
  <p><sub>FROM YOUR DESKTOP LIBRARY TO YOUR PS2 SETUP.</sub></p>
</div>

1. **Add** one or more supported video files.
2. **Choose** a resolution preset or enter custom dimensions.
3. **Set** the video bitrate to Small, Normal, or High.
4. **Convert** and track progress in the app.
5. **Transfer** the resulting AVI files to media supported by your PS2 homebrew player.

## Output profile

PS2VC uses the following built-in presets and encoding settings:

| Profile | Output size | Frame rate target |
|---|---:|---:|
| NTSC · Recommended | 640 × 480 | 29.97 fps |
| PAL | 720 × 576 | 25 fps |
| Light | 512 × 384 | 29.97 fps |
| Custom | Even dimensions: 160–720 × 128–576 | Selected automatically from the chosen height |

| Encoding field | Setting |
|---|---|
| Container | AVI |
| Video | MPEG-4 (`XVID` tag), `yuv420p` |
| Video bitrate options | 1000 / 1500 / 2000 kbps |
| Audio | MP3, 128 kbps, 48 kHz, stereo |

> **Having playback trouble?** Try the **Light 512 × 384** preset and **1000 kbps** quality first. Actual playback can also depend on the media player and the video source.

## Quick start

1. Launch `ps2vc`.
2. Select **Add videos…** and choose your `.mp4`, `.m4v`, or `.mkv` files.
3. Choose a resolution and quality.
4. Press **Convert**.
5. Find the converted files next to their originals.

PS2VC writes a new file beside each source:

```text
my-video.mp4       → my-video_ps2.avi
```

If that output name already exists, PS2VC chooses the next available name instead of replacing it:

```text
my-video_ps2_2.avi
my-video_ps2_3.avi
```

## Playing on a PS2

PS2VC prepares the video files; it is **not** a media player for the console itself. To watch the output, use a compatible PS2 homebrew media player — for example, **SMS (Simple Media System)**.

A typical USB workflow is:

1. Prepare a USB drive with a filesystem and layout supported by your PS2 setup.
2. Copy the converted `_ps2.avi` files to the drive.
3. Connect it to the console.
4. Open the files from your compatible homebrew media player.

Compatibility can vary with the player, source file, and encoding settings, so test a short clip first.

## Build from source

The project includes a Makefile for building **Linux and Windows targets from Linux**. The Windows target uses the MinGW-w64 cross-compiler.

### 1. Install build dependencies

On Ubuntu or Debian-based systems:

```bash
sudo apt update
sudo apt install g++ make cmake git curl unzip xz-utils libfltk1.3-dev mingw-w64
```

### 2. Build

```bash
make            # Build Linux and Windows
make linux      # Build the Linux version only
make windows    # Cross-build the Windows version only
```

### 3. Run

```bash
./dist/linux/ps2vc
```

The Windows executable is created at:

```text
dist/windows/ps2vc.exe
```

### Build outputs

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

The Makefile downloads the required FFmpeg build during the first build. The Windows build also fetches and builds FLTK 1.3.11 for the MinGW-w64 target. **An internet connection is required for the initial dependency downloads.** Keep the bundled `ffmpeg` and `ffprobe` executables beside the PS2VC application.

Clean generated build outputs:

```bash
make clean       # Remove dist/
make distclean   # Remove dist/ and downloaded dependencies
```

## Under the hood

| Component | Role |
|---|---|
| **C++17** | Application and conversion workflow |
| **FLTK** | Native desktop user interface |
| **FFmpeg / ffprobe** | Media probing, video encoding, and audio encoding |
| **Make** | Linux and Windows build targets |
| **MinGW-w64** | Windows cross-compilation from Linux |

## Credits & legal

- [FFmpeg](https://ffmpeg.org/) — media processing.
- [BtbN FFmpeg Builds](https://github.com/BtbN/FFmpeg-Builds) — prebuilt FFmpeg binaries used by the Makefile.
- [FLTK](https://www.fltk.org/) — Fast Light Toolkit.

PS2VC's source code is distributed under the **MIT License**. See [`LICENSE`](LICENSE).

The FFmpeg binaries included in build outputs are separately licensed under **GPL v3**; the corresponding `FFMPEG-LICENSE.txt` is generated alongside them. FFmpeg is not relicensed under the project's MIT License.

PlayStation and PS2 are trademarks of Sony Interactive Entertainment. PS2VC is an independent community project and is **not affiliated with, endorsed by, or sponsored by Sony**.

## Issues & contributions

Found a bug, have a compatibility report, or want to improve PS2VC? Open an issue or start a discussion in the [GitHub repository](https://github.com/bynerixx/ps2vc).

<div align="center">
  <sub>KEEP THE OLD HARDWARE PLAYING.</sub>
</div>
