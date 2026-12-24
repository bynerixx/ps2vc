#  ps2vc — PS2 Video Converter

Turn your MP4 videos into PlayStation 2 friendly AVI files in a few clicks.
A small, simple desktop app for **Windows** and **Linux**, written in C++ (FLTK) and powered by FFmpeg.

##  Features

- **Batch conversion:** add many videos and convert them in one go
- **PS2 presets:** NTSC 640x480, PAL 720x576, and a light 512x384 mode
- **Custom resolution:** any even size from 160x128 to 720x576
- **3 quality levels:** 1000, 1500 or 2000 kbps video
- **Correct picture shape:** black bars are added instead of stretching (4:3 output)
- **Frame rate limit:** high frame rates are reduced to 25 or 29.97 fps
- **PS2 friendly format:** Xvid (MPEG-4) video and MP3 stereo audio in AVI
- **Progress bar and Cancel button**
- **Right-click → Remove** to drop a video from the list
- **Safe output:** saved next to the original as `name_ps2.avi`, never overwriting existing files
- Accepts `.mp4`, `.m4v` and `.mkv`

##  Windows

1. Download the Windows package from the **Releases** page.
2. Extract the whole folder.
3. Keep `ps2vc.exe`, `ffmpeg.exe` and `ffprobe.exe` together.
4. Double-click `ps2vc.exe`.

##  Linux (Ubuntu / Debian)

1. Download the Linux package from the **Releases** page and extract it.
2. Install the UI library and run:

```bash
sudo apt install libfltk1.3
chmod +x ps2vc ffmpeg ffprobe
./ps2vc
```

##  How to use

1. Click **Add videos...**
2. Choose a **Resolution** (for `Custom`, type width and height).
3. Choose a **Quality**.
4. Click **Convert**.

##  Playing on your PS2

The PS2 cannot play AVI files by itself. You need a homebrew media player such as **SMS (Simple Media System)**.

1. Format your USB drive as **FAT32** (maximum 4 GB per file).
2. Copy the `_ps2.avi` files to it.
3. Open them with SMS.

**Video stutters?** Use *Small* quality or the *512x384* preset.

##  Build from source

Both versions are built on Linux (tested on Ubuntu 24.04).

```bash
sudo apt install g++ make cmake git curl unzip xz-utils libfltk1.3-dev mingw-w64
make            # Linux and Windows
make linux      # Linux only
make windows    # Windows only
make clean      # remove builds
make distclean  # also remove downloads
```

The first build needs internet: FFmpeg and the FLTK source are downloaded automatically.
Results are in `dist/linux/` and `dist/windows/`.

##  Credits

- [FFmpeg](https://ffmpeg.org) (GPL builds by [BtbN](https://github.com/BtbN/FFmpeg-Builds))
- [FLTK](https://www.fltk.org)

PlayStation and PS2 are trademarks of Sony. This project is not affiliated with Sony.

##  License

The ps2vc source code is released under the [MIT License](LICENSE).
Release packages include FFmpeg, which is licensed under the GPL v3 (see `FFMPEG-LICENSE.txt` in each package).
FFmpeg source: https://github.com/FFmpeg/FFmpeg
