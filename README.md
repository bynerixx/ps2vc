# PS2VC — PlayStation 2 Video Converter

<p align="center">
  <img src="assets/ps2vc-hero.jpg" alt="PS2VC — PlayStation 2 Video Converter" width="100%" />
</p>

<p align="center">
  <strong>Give your videos a second life on the PlayStation 2.</strong><br />
  Convert modern video files into PS2-friendly AVI files — simply, in batches, and with sensible presets.
</p>

<p align="center">
  <a href="https://github.com/bynerixx/ps2vc/releases"><img src="https://img.shields.io/github/v/release/bynerixx/ps2vc?style=flat-square&color=1677d2" alt="Latest release" /></a>
  <a href="https://github.com/bynerixx/ps2vc/blob/main/LICENSE"><img src="https://img.shields.io/github/license/bynerixx/ps2vc?style=flat-square&color=e8dfc9" alt="MIT License" /></a>
  <a href="https://github.com/bynerixx/ps2vc"><img src="https://img.shields.io/github/stars/bynerixx/ps2vc?style=flat-square&color=1677d2" alt="GitHub stars" /></a>
</p>

---

## What is PS2VC?

**PS2VC** is a lightweight desktop video converter for **Windows and Linux**. It converts common video formats into AVI files designed for playback on a PlayStation 2 using homebrew media software.

Built with **C++**, **FLTK**, and **FFmpeg**, PS2VC keeps the process straightforward: select your videos, choose a preset, convert, and enjoy them on your PS2.

## Features

| Feature | Details |
| --- | --- |
| Batch conversion | Convert multiple videos in one run |
| PS2-friendly output | Xvid (MPEG-4) video + MP3 stereo audio in AVI |
| Built-in presets | NTSC 640×480, PAL 720×576, and 512×384 |
| Custom resolution | Even dimensions from 160×128 to 720×576 |
| Quality options | 1000, 1500, or 2000 kbps |
| Aspect ratio handling | Adds black bars instead of stretching |
| Frame-rate handling | Reduces high frame rates to 25 or 29.97 fps |
| Conversion controls | Progress indicator and Cancel button |
| Queue management | Right-click an item to remove it |
| Safe output | Saves as `name_ps2.avi` without overwriting existing files |

**Supported input formats:** `.mp4`, `.m4v`, `.mkv`.

## Get PS2VC

Download the latest packaged version from **[GitHub Releases](https://github.com/bynerixx/ps2vc/releases)**.

### Windows

1. Download and extract the Windows release package.
2. Keep `ps2vc.exe`, `ffmpeg.exe`, and `ffprobe.exe` together.
3. Launch `ps2vc.exe`.

### Linux — Ubuntu / Debian

Install FLTK:

```bash
sudo apt install libfltk1.3
```

Make the bundled executables runnable:

```bash
chmod +x ps2vc ffmpeg ffprobe
./ps2vc
```

## Quick start

1. Open PS2VC and click **Add videos…**.
2. Select your video files.
3. Choose a resolution preset or select **Custom**.
4. Choose a quality level.
5. Click **Convert**.

Your converted files will be saved beside the originals with the `_ps2.avi` suffix.

## Playing videos on your PS2

The PlayStation 2 does not natively play these AVI files. You need a homebrew media player such as **SMS (Simple Media System)**.

1. Format a USB drive as **FAT32**.
2. Copy your converted `_ps2.avi` files to it.
3. Connect the drive to your PS2.
4. Open the videos with SMS.

> **Playback tip:** If a video stutters, try the 512×384 preset or the lower 1000 kbps quality option.

## Build from source

Both Linux and Windows builds are produced on Linux. The project has been tested on **Ubuntu 24.04**.

Install the dependencies:

```bash
sudo apt install g++ make cmake git curl unzip xz-utils libfltk1.3-dev mingw-w64
```

Build using Make:

```bash
make            # Build Linux and Windows
make linux      # Linux only
make windows    # Windows only
make clean      # Remove build outputs
make distclean  # Also remove downloaded dependencies
```

The first build requires an internet connection because FFmpeg and the FLTK source are downloaded automatically.

Build outputs:

- `dist/linux/`
- `dist/windows/`

## Built with

- **C++** — application logic
- **FLTK** — desktop interface
- **FFmpeg** — video and audio conversion

## Credits & legal

- [FFmpeg](https://ffmpeg.org/) — media processing
- [BtbN FFmpeg Builds](https://github.com/BtbN/FFmpeg-Builds)
- [FLTK](https://www.fltk.org/)

PlayStation and PS2 are trademarks of Sony Interactive Entertainment. PS2VC is an independent project and is not affiliated with or endorsed by Sony.

## License

The PS2VC source code is released under the **MIT License**. See [LICENSE](LICENSE).

Release packages also include FFmpeg, licensed under **GPL v3**. The corresponding `FFMPEG-LICENSE.txt` is included in each release package.
