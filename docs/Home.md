# ps2vc Wiki

## Contents
- [Quick start](#quick-start)
- [Output settings](#output-settings)
- [Troubleshooting](#troubleshooting)
- [Building](#building)
- [Contributing](#contributing)

## Quick start
1. **Add videos...** (`.mp4`, `.m4v`, `.mkv`). Right-click a file to remove it.
2. Choose **Resolution** and **Quality**.
3. Optional: **Browse...** to choose the save folder. **Reset** saves next to the source.
4. Click **Convert**.

## Output settings
| Item | Value |
|---|---|
| Container | AVI |
| Video | MPEG-4 (Xvid tag), no B-frames |
| Audio | MP3, 128 kbps, 48 kHz, stereo |
| Presets | 640x480, 720x576, 512x384, custom |
| Video bitrate | 1000 / 1500 / 2000 kbps |

## Troubleshooting
| Problem | Try |
|---|---|
| Video stutters | Lower quality or use 512x384 |
| File will not copy to USB | FAT32 limit is 4 GB per file |
| "cannot run ffmpeg" | Keep `ffmpeg` and `ffprobe` next to the app |

## Building
Run `make` on Linux. See the [README](../README.md) for requirements.

## Contributing
Open an issue with your OS, PS2 model, player version and the steps to reproduce.
