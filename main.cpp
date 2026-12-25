// MP4 -> AVI (Xvid + MP3) converter for PS2 players such as SMS
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_Progress.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Int_Input.H>
#include <FL/Fl_Menu_Item.H>
#include <FL/Fl_Native_File_Chooser.H>
#include <FL/fl_ask.H>
#include <FL/Fl_Output.H>
#include <FL/fl_draw.H>
#include <atomic>
#include <cstdlib>
#include <filesystem>
#include <functional>
#include <string>
#include <thread>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#else
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace fs = std::filesystem;
using std::string;
using Args = std::vector<string>;
using LineFn = std::function<void(const string&)>;
static std::atomic<bool> cancelled{false};

#ifdef _WIN32
static std::wstring widen(const string& s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], n);
    w.resize(n - 1);
    return w;
}
static std::wstring quote(const std::wstring& a) {
    std::wstring o = L"\"";
    size_t slashes = 0;
    for (wchar_t c : a) {
        if (c == L'\\') { ++slashes; continue; }
        o.append(c == L'"' ? slashes * 2 + 1 : slashes, L'\\');
        slashes = 0;
        o += c;
    }
    o.append(slashes * 2, L'\\');
    return o + L"\"";
}
#endif

// Prefers a bundled tool next to the app. Windows searches there by itself.
static string tool(const char* name) {
#ifndef _WIN32
    std::error_code ec;
    fs::path local = fs::read_symlink("/proc/self/exe", ec).parent_path() / name;
    if (!ec && fs::exists(local, ec)) return local.string();
#endif
    return name;
}

// Runs a program without a shell; passes each output line to onLine.
static int run(const Args& args, const LineFn& onLine) {
    string pending;
    char buf[4096];
    auto feed = [&](size_t n) {
        pending.append(buf, n);
        size_t p;
        while ((p = pending.find('\n')) != string::npos) {
            string line = pending.substr(0, p);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            pending.erase(0, p + 1);
            onLine(line);
        }
    };
#ifdef _WIN32
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    HANDLE rd, wr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return -1;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    HANDLE nul = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ, &sa, OPEN_EXISTING, 0, nullptr);
    std::wstring cmd;
    for (auto& a : args) cmd += quote(widen(a)) + L" ";
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = nul;
    si.hStdOutput = si.hStdError = wr;
    PROCESS_INFORMATION pi{};
    BOOL ok = CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, TRUE, CREATE_NO_WINDOW,
                             nullptr, nullptr, &si, &pi);
    CloseHandle(wr);
    CloseHandle(nul);
    if (!ok) { CloseHandle(rd); return -1; }
    DWORD n;
    while (ReadFile(rd, buf, sizeof(buf), &n, nullptr) && n) {
        feed(n);
        if (cancelled) TerminateProcess(pi.hProcess, 1);
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    CloseHandle(rd);
    return (int)code;
#else
    std::vector<char*> argv;
    for (auto& a : args) argv.push_back(const_cast<char*>(a.c_str()));
    argv.push_back(nullptr);
    int fd[2];
    if (pipe(fd)) return -1;
    pid_t pid = fork();
    if (pid == 0) {
        dup2(fd[1], 1);
        dup2(fd[1], 2);
        close(fd[0]);
        close(fd[1]);
        execvp(argv[0], argv.data());
        _exit(127);
    }
    close(fd[1]);
    if (pid < 0) { close(fd[0]); return -1; }
    ssize_t n;
    while ((n = read(fd[0], buf, sizeof(buf))) > 0) {
        feed(n);
        if (cancelled) kill(pid, SIGTERM);
    }
    close(fd[0]);
    int st = 0;
    waitpid(pid, &st, 0);
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
#endif
}

struct Preset { const char* name; int w, h, cw, ch; double fps; const char* rate; };
static const Preset presets[] = {
    {"NTSC 640x480 (recommended)", 640, 480, 640, 480, 29.97, "30000/1001"},
    {"PAL 720x576", 720, 576, 768, 576, 25.0, "25"},
    {"Light 512x384", 512, 384, 512, 384, 29.97, "30000/1001"}};
static const int bitrates[] = {1000, 1500, 2000};

static std::vector<string> files;
static Fl_Output* outDir;  // empty = next to the source video
static bool busy = false, closing = false;

// File list with a right-click "Remove" menu
class FileList : public Fl_Hold_Browser {
public:
    using Fl_Hold_Browser::Fl_Hold_Browser;
    int handle(int event) override {
        if (event != FL_PUSH || Fl::event_button() != FL_RIGHT_MOUSE)
            return Fl_Hold_Browser::handle(event);
        void* item = find_item(Fl::event_y());
        if (!item || busy) return 1;
        int line = lineno(item);
        value(line);
        Fl_Menu_Item menu[2] = {};
        menu[0].label("Remove");
        if (menu->popup(Fl::event_x(), Fl::event_y())) {
            remove(line);
            files.erase(files.begin() + line - 1);
            redraw();
        }
        return 1;
    }
};

static Fl_Window* win;
static FileList* list;
static Fl_Choice *preset, *quality;
static Fl_Button *addBtn, *clearBtn, *goBtn;
static Fl_Progress* bar;
static Fl_Int_Input *widthIn, *heightIn;
static Fl_Box* status;
static std::thread worker;

struct Msg { int percent; string status, error; bool done; };

static void onMsg(void* p) {  // runs on the UI thread
    Msg* m = static_cast<Msg*>(p);
    if (m->percent >= 0) bar->value((float)m->percent);
    if (!m->status.empty()) status->copy_label(m->status.c_str());
    if (m->done) {
        worker.join();
        busy = false;
        goBtn->label("Convert");
        addBtn->activate();
        clearBtn->activate();
        if (closing) win->hide();
        else if (!m->error.empty()) fl_alert("%s", m->error.c_str());
    }
    win->redraw();
    delete m;
}
static void post(int percent, string text = "", string error = "", bool done = false) {
    Fl::awake(onMsg, new Msg{percent, std::move(text), std::move(error), done});
}

static void convert(std::vector<string> in, Preset p, int kbps, string outdir) {
    size_t ok = 0;
    string errors;
    for (size_t i = 0; i < in.size() && !cancelled; ++i) {
        fs::path part;
        try {
            fs::path src = fs::u8path(in[i]);
            string stem = src.stem().u8string();
            fs::path folder = outdir.empty() ? src.parent_path() : fs::u8path(outdir);
            fs::path out = folder / fs::u8path(stem + "_ps2.avi");
            for (int k = 2; fs::exists(out); ++k)
                out = folder / fs::u8path(stem + "_ps2_" + std::to_string(k) + ".avi");
            double duration = 0, fps = 0;
            run({tool("ffprobe"), "-v", "error", "-select_streams", "v:0", "-show_entries",
                 "stream=avg_frame_rate:format=duration", "-of", "default=nw=1", in[i]},
                [&](const string& l) {
                    if (l.rfind("duration=", 0) == 0) duration = std::atof(l.c_str() + 9);
                    if (l.rfind("avg_frame_rate=", 0) == 0) {
                        double num = std::atof(l.c_str() + 15);
                        double den = std::atof(l.c_str() + l.find('/') + 1);
                        if (den > 0) fps = num / den;
                    }
                });
            string size = std::to_string(p.cw) + ":" + std::to_string(p.ch);
            string vf = "scale=trunc(iw*sar/2)*2:ih,setsar=1,scale=" + size +
                        ":force_original_aspect_ratio=decrease:force_divisible_by=2,pad=" + size +
                        ":(ow-iw)/2:(oh-ih)/2,scale=" + std::to_string(p.w) + ":" +
                        std::to_string(p.h) + ",setdar=4/3";
            if (fps <= 0 || fps > p.fps + 0.01) vf += string(",fps=") + p.rate;
            part = out;
            part.replace_extension(".part");
            post(0, std::to_string(i + 1) + "/" + std::to_string(in.size()) + " converting...");
            string log;
            int code = run({tool("ffmpeg"), "-hide_banner", "-y", "-nostats", "-loglevel", "error",
                "-progress", "pipe:1", "-i", in[i], "-map", "0:v:0", "-map", "0:a:0?",
                "-vf", vf, "-c:v", "mpeg4", "-vtag", "XVID",
                "-b:v", std::to_string(kbps) + "k", "-maxrate", std::to_string(kbps * 2) + "k",
                "-bufsize", "2M", "-bf", "0", "-g", "250", "-pix_fmt", "yuv420p",
                "-c:a", "libmp3lame", "-b:a", "128k", "-ar", "48000", "-ac", "2",
                "-f", "avi", part.u8string()},
                [&](const string& l) {
                    if (l.rfind("out_time_us=", 0) == 0) {
                        if (duration > 0) {
                            int pc = (int)(std::atof(l.c_str() + 12) / 1e4 / duration);
                            post(pc < 0 ? 0 : pc > 100 ? 100 : pc);
                        }
                    } else if (l.find(' ') != string::npos && log.size() < 600) {
                        log += l + "\n";
                    }
                });
            if (!cancelled) {
                if (code == 0) { fs::rename(part, out); ++ok; }
                else errors += stem + ": " + (log.empty() ? "cannot run ffmpeg\n" : log);
            }
        } catch (const std::exception& e) {
            errors += string(e.what()) + "\n";
        }
        std::error_code ec;
        if (!part.empty()) fs::remove(part, ec);
    }
    post(ok == in.size() ? 100 : 0,
         "Converted " + std::to_string(ok) + " of " + std::to_string(in.size()), errors, true);
}

static void onAdd(Fl_Widget*, void*) {
    Fl_Native_File_Chooser fc;
    fc.type(Fl_Native_File_Chooser::BROWSE_MULTI_FILE);
    fc.filter("Video\t*.{mp4,MP4,m4v,mkv}");
    if (fc.show() != 0) return;
    for (int i = 0; i < fc.count(); ++i) {
        files.push_back(fc.filename(i));
        list->add(fs::u8path(files.back()).filename().u8string().c_str());
    }
}
static void onBrowse(Fl_Widget*, void*) {
    Fl_Native_File_Chooser fc;
    fc.type(Fl_Native_File_Chooser::BROWSE_DIRECTORY);
    if (fc.show() == 0) outDir->value(fc.filename());
}
static void onReset(Fl_Widget*, void*) { outDir->value(""); }
static void onClear(Fl_Widget*, void*) { files.clear(); list->clear(); }
static const int CUSTOM = 3;  // index after the fixed presets
static void onPreset(Fl_Widget*, void*) {
    if (preset->value() == CUSTOM) { widthIn->activate(); heightIn->activate(); }
    else { widthIn->deactivate(); heightIn->deactivate(); }
}
static void onGo(Fl_Widget*, void*) {
    if (busy) { cancelled = true; return; }
    if (files.empty()) { fl_message("Add at least one video first."); return; }
    Preset p;
    if (preset->value() == CUSTOM) {
        int w = std::atoi(widthIn->value()), h = std::atoi(heightIn->value());
        if (w < 160 || w > 720 || h < 128 || h > 576 || w % 2 || h % 2) {
            fl_alert("Use even numbers: width 160-720, height 128-576.");
            return;
        }
        int cw = (h * 4 / 3 + 1) / 2 * 2;  // 4:3 TV picture
        bool pal = h > 480;
        p = {"Custom", w, h, cw, h, pal ? 25.0 : 29.97, pal ? "25" : "30000/1001"};
    } else {
        p = presets[preset->value()];
    }
    busy = true;
    cancelled = false;
    goBtn->label("Cancel");
    addBtn->deactivate();
    clearBtn->deactivate();
    worker = std::thread(convert, files, p, bitrates[quality->value()], string(outDir->value()));
}
static void onClose(Fl_Widget*, void*) {
    if (!busy) { win->hide(); return; }
    closing = cancelled = true;
}

// Dark navy with bright blue accents
static void theme() {
    Fl::scheme("gtk+");
    Fl::background(20, 30, 70);
    Fl::background2(8, 12, 36);
    Fl::foreground(225, 235, 255);
    Fl::set_color(FL_SELECTION_COLOR, 0, 112, 209);
}

int main(int argc, char** argv) {
    Fl::lock();
    theme();
    win = new Fl_Window(480, 458, "ps2vc");
    addBtn = new Fl_Button(10, 10, 120, 28, "Add videos...");
    clearBtn = new Fl_Button(350, 10, 120, 28, "Clear list");
    list = new FileList(10, 46, 460, 170);
    list->format_char(0);
    preset = new Fl_Choice(100, 226, 370, 28, "Resolution");
    for (auto& p : presets) preset->add(p.name);
    preset->add("Custom");
    preset->value(0);
    preset->callback(onPreset);
    widthIn = new Fl_Int_Input(100, 260, 80, 28, "Width");
    heightIn = new Fl_Int_Input(250, 260, 80, 28, "Height");
    widthIn->value("640");
    heightIn->value("448");
    onPreset(nullptr, nullptr);
    quality = new Fl_Choice(100, 294, 370, 28, "Quality");
    quality->add("Small (1000k)|Normal (1500k)|High (2000k)");
    quality->value(1);
    bar = new Fl_Progress(10, 366, 460, 20);
    bar->maximum(100);
    bar->selection_color(fl_rgb_color(0, 160, 255));
    status = new Fl_Box(10, 390, 460, 22, "Leave Save to empty to use the source folder.");
    goBtn = new Fl_Button(10, 418, 460, 30, "Convert");
    outDir = new Fl_Output(100, 328, 230, 28, "Save to");
    Fl_Button* browseBtn = new Fl_Button(336, 328, 80, 28, "Browse...");
    Fl_Button* resetBtn = new Fl_Button(420, 328, 50, 28, "Reset");
    browseBtn->callback(onBrowse);
    resetBtn->callback(onReset);
    Fl_Button* blue[] = {addBtn, clearBtn, browseBtn, resetBtn, goBtn};
    for (auto* b : blue) {
        b->color(fl_rgb_color(0, 90, 180));
        b->labelcolor(FL_WHITE);
    }
    addBtn->callback(onAdd);
    clearBtn->callback(onClear);
    goBtn->callback(onGo);
    win->callback(onClose);
    win->end();
#ifdef _WIN32
    if (HICON ico = LoadIconW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(101)))
        win->icon((const void*)ico);
#endif
    win->show(argc, argv);
    return Fl::run();
}
