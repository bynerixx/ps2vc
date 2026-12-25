.RECIPEPREFIX := >
FLTK_VER := 1.3.11
FF_URL := https://github.com/BtbN/FFmpeg-Builds/releases/download/latest
FF_WIN := ffmpeg-master-latest-win64-gpl.zip
FF_LIN := ffmpeg-master-latest-linux64-gpl.tar.xz

WINCC := x86_64-w64-mingw32-gcc-posix
WINCXX := x86_64-w64-mingw32-g++-posix
WINFLTK := deps/fltk-win
L := dist/linux
W := dist/windows

# The icon is embedded in the .exe only if assets/icon.ico exists
ICON := $(wildcard assets/icon.ico)
ICON_OBJ := $(if $(ICON),deps/icon.o)

all: linux windows
linux: $(L)/ps2vc $(L)/ffmpeg
windows: $(W)/ps2vc.exe $(W)/ffmpeg.exe

$(L)/ps2vc: main.cpp
> mkdir -p $(L)
> g++ -std=c++17 -O2 -pthread $$(fltk-config --cxxflags) $< -o $@ $$(fltk-config --ldflags)

$(WINFLTK)/lib/libfltk.a:
> rm -rf deps/fltk-src deps/fltk-build
> git clone --depth 1 --branch release-$(FLTK_VER) https://github.com/fltk/fltk.git deps/fltk-src
> cmake -S deps/fltk-src -B deps/fltk-build -DCMAKE_SYSTEM_NAME=Windows \
>   -DCMAKE_C_COMPILER=$(WINCC) -DCMAKE_CXX_COMPILER=$(WINCXX) \
>   -DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres -DCMAKE_BUILD_TYPE=Release \
>   -DCMAKE_INSTALL_PREFIX="$$PWD/$(WINFLTK)" -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
>   -DOPTION_BUILD_EXAMPLES=OFF -DFLTK_BUILD_TEST=OFF -DOPTION_USE_GL=OFF \
>   -DOPTION_BUILD_HTML_DOCUMENTATION=OFF -DOPTION_BUILD_PDF_DOCUMENTATION=OFF
> cmake --build deps/fltk-build -j$$(nproc)
> cmake --install deps/fltk-build

deps/icon.o: assets/icon.ico
> mkdir -p deps
> echo '101 ICON "assets/icon.ico"' > deps/icon.rc
> x86_64-w64-mingw32-windres deps/icon.rc -o $@

$(W)/ps2vc.exe: main.cpp $(WINFLTK)/lib/libfltk.a $(ICON_OBJ)
> mkdir -p $(W)
> $(WINCXX) -std=c++17 -O2 -I$(WINFLTK)/include -DWIN32 $< $(ICON_OBJ) -o $@ -static -mwindows \
>   -L$(WINFLTK)/lib -lfltk -lole32 -luuid -lcomctl32 -lcomdlg32 -lgdi32

deps/$(FF_WIN) deps/$(FF_LIN):
> mkdir -p deps
> curl -fL -o $@.tmp $(FF_URL)/$(notdir $@)
> mv $@.tmp $@

$(W)/ffmpeg.exe: deps/$(FF_WIN)
> mkdir -p $(W)
> unzip -o -j $< '*/bin/ffmpeg.exe' '*/bin/ffprobe.exe' -d $(W)
> unzip -p $< '*/LICENSE.txt' > $(W)/FFMPEG-LICENSE.txt
> touch $@

$(L)/ffmpeg: deps/$(FF_LIN)
> mkdir -p $(L)
> tar -xJf $< -C $(L) --strip-components=2 --wildcards '*/bin/ffmpeg' '*/bin/ffprobe'
> tar -xJf $< -O --wildcards '*/LICENSE.txt' > $(L)/FFMPEG-LICENSE.txt
> touch $@

clean:
> rm -rf dist

distclean: clean
> rm -rf deps

.PHONY: all linux windows clean distclean
