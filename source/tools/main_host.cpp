// Headless x86-64 harness for the AeroGauge recomp: null renderer that
// completes every display list at once, silent audio, no input. It logs
// what the game does so a boot hang can be found off the console.
#include <cstdio>
#include <cstring>
#include <cinttypes>
#include <atomic>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <mutex>
#include <vector>
#include <string>
#include <iterator>
#include "librecomp/rsp.hpp"
#include "librecomp/game.hpp"
#include "librecomp/overlays.hpp"
#include "ultramodern/ultra64.h"
#include "ultramodern/ultramodern.hpp"
#include "ultramodern/renderer_context.hpp"
#include "ultramodern/events.hpp"
#include "ultramodern/input.hpp"
#include "ultramodern/error_handling.hpp"
#include "ultramodern/threads.hpp"

extern "C" void recomp_entrypoint(uint8_t* rdram, recomp_context* ctx);
extern RspUcodeFunc aspMain;
#include "recomp_overlays.inl"
static void register_overlays() {
    recomp::overlays::register_overlays({section_table, num_sections, num_sections},
                                        {overlay_sections_by_index, std::size(overlay_sections_by_index)});
}

std::atomic<int> g_dls{0}, g_aud{0}, g_vis{0}, g_under{0};
static std::atomic<size_t> g_audio_frames{0};

class NullCtx : public ultramodern::renderer::RendererContext {
public:
    NullCtx() { setup_result = ultramodern::renderer::SetupResult::Success; }
    bool valid() override { return true; }
    bool update_config(const ultramodern::renderer::GraphicsConfig&, const ultramodern::renderer::GraphicsConfig&) override { return true; }
    void enable_instant_present() override {}
    void send_dl(const OSTask*) override { g_dls++; }
    void send_dummy_workload(uint32_t) override {}
    void update_screen() override {}
    void shutdown() override {}
    uint32_t get_display_framerate() const override { return 60; }
    float get_resolution_scale() const override { return 1.0f; }
};
static uint8_t* g_rdram;
static uint32_t rd32(uint32_t a){ return *(uint32_t*)(g_rdram + (a - 0x80000000u)); }
std::unique_ptr<ultramodern::renderer::RendererContext> make_ctx(uint8_t* rd, ultramodern::renderer::WindowHandle, bool) {
    g_rdram = rd;
    return std::make_unique<NullCtx>();
}
RspUcodeFunc* get_ucode(const OSTask* task) {
    if (task->t.type == M_AUDTASK) { g_aud++; return aspMain; }
    fprintf(stderr, "Unknown task: %" PRIu32 "\n", task->t.type);
    return nullptr;
}
static std::atomic<double> g_q{0};
static std::atomic<double> g_rate{22050};
static std::chrono::steady_clock::time_point g_t0 = std::chrono::steady_clock::now();
static double drained() {
    static double q = 0; static auto last = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();
    q -= std::chrono::duration<double>(now - last).count() * g_rate; last = now;
    if (q < 0) q = 0;
    return q;
}
static std::mutex g_qm; static double g_queued = 0; static auto g_last = std::chrono::steady_clock::now();
static void drain() { auto now = std::chrono::steady_clock::now(); g_queued -= std::chrono::duration<double>(now - g_last).count() * g_rate; g_last = now; if (g_queued < 0) { g_queued = 0; g_under++; } }
void q_samples(int16_t*, size_t n) { std::lock_guard l(g_qm); drain(); g_queued += n / 2; g_audio_frames += n / 2; }
size_t frames_rem() { std::lock_guard l(g_qm); drain(); return (size_t)g_queued; }
void set_freq(uint32_t f) { g_rate = f; fprintf(stderr, "audio freq %u\n", f); }
void poll() {}
// INPUT="sec:buttons(hex)[:x:y],...": held for 0.15 s from that second on
// (a stick entry holds until the next one).
struct Step { double t; uint16_t b; float x, y; };
static std::vector<Step> g_steps;
static void load_steps() {
    const char* e = getenv("INPUT"); if (!e) return;
    std::string s = e; size_t p = 0;
    while (p < s.size()) {
        size_t q = s.find(',', p); if (q == std::string::npos) q = s.size();
        double t = 0; unsigned b = 0; float x = 0, y = 0;
        sscanf(s.substr(p, q - p).c_str(), "%lf:%x:%f:%f", &t, &b, &x, &y);
        g_steps.push_back({t, (uint16_t)b, x, y}); p = q + 1;
    }
}
bool get_in(int n, uint16_t* b, float* x, float* y) {
    *b = 0; *x = 0; *y = 0;
    if (n != 0) return false;
    double now = std::chrono::duration<double>(std::chrono::steady_clock::now() - g_t0).count();
    for (auto& s : g_steps) if (now >= s.t) { *x = s.x; *y = s.y; if (now < s.t + 0.15 || s.x || s.y) *b |= s.b; else *b = 0; }
    return true;
}
void rumble(int, bool) {}
ultramodern::input::connected_device_info_t devinfo(int n) {
    ultramodern::input::connected_device_info_t i{};
    i.connected_device = n == 0 ? ultramodern::input::Device::Controller : ultramodern::input::Device::None;
    i.connected_pak = ultramodern::input::Pak::None;
    return i;
}
void* create_gfx() { return nullptr; }
ultramodern::renderer::WindowHandle create_window(void*) { return {}; }
void update_gfx(void*) {
    static auto last = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();
    if (now - last > std::chrono::seconds(1)) {
        last = now;
        fprintf(stderr, "STAT dl=%d aud=%d audio_frames=%zu underruns=%d\n", g_dls.load(), g_aud.load(), g_audio_frames.load(), g_under.load());
        if (g_rdram) {
            // SNAP="sec:file,...": writes the 4 MB of RDRAM (words in host order) at that second
            static double t0s = 0; static std::string snaps = getenv("SNAP") ? getenv("SNAP") : "";
            double nowt = std::chrono::duration<double>(now - g_t0).count(); (void)t0s;
            size_t c = snaps.find(':');
            if (c != std::string::npos && nowt >= atof(snaps.c_str())) {
                size_t q = snaps.find(','); std::string f = snaps.substr(c + 1, q == std::string::npos ? q : q - c - 1);
                if (FILE* o = fopen(f.c_str(), "wb")) { fwrite(g_rdram, 1, 0x400000, o); fclose(o); }
                snaps = q == std::string::npos ? "" : snaps.substr(q + 1);
            }
            if (const char* e = getenv("DUMP")) {
                char buf[512]; strncpy(buf, e, sizeof buf - 1); buf[sizeof buf - 1] = 0;
                for (char* t = strtok(buf, ","); t; t = strtok(nullptr, ",")) {
                    uint32_t a = strtoul(t, nullptr, 16);
                    fprintf(stderr, "  %08X: %08X\n", a, rd32(a));
                }
            }
        }
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
}
void vi_cb() { g_vis++; }
void msgbox(const char* m) { fprintf(stderr, "MSGBOX: %s\n", m); }
std::string tname(const OSThread* t) { return "[Game] " + std::to_string(t->id); }

int main(int argc, char** argv) {
    load_steps();
    recomp::register_config_path(std::filesystem::path(argc > 1 ? argv[1] : "."));
    recomp::GameEntry e{
        .rom_hash = 0x89ea0690f3e22201ULL,
        .internal_name = "AEROGAUGE",
        .display_name = "AeroGauge",
        .game_id = u8"aerogauge.n64.us",
        .mod_game_id = "aerogauge",
        .save_type = recomp::SaveType::Eep4k,
        .thumbnail_bytes = {},
        .is_enabled = false,
        .decompression_routine = nullptr,
        .has_compressed_code = false,
        .entrypoint_address = (gpr)(int32_t)0x80000400,
        .entrypoint = recomp_entrypoint,
    };
    recomp::register_game(e);
    register_overlays();
    recomp::check_all_stored_roms();
    if (!recomp::is_rom_valid(u8"aerogauge.n64.us")) { fprintf(stderr, "ROM not valid\n"); return 1; }

    recomp::Configuration cfg{};
    recomp::Version::from_string("1.0.0", cfg.project_version);
    cfg.rsp_callbacks.get_rsp_microcode = get_ucode;
    cfg.renderer_callbacks.create_render_context = make_ctx;
    cfg.audio_callbacks = {q_samples, frames_rem, set_freq};
    cfg.input_callbacks.poll_input = poll;
    cfg.input_callbacks.get_input = get_in;
    cfg.input_callbacks.set_rumble = rumble;
    cfg.input_callbacks.get_connected_device_info = devinfo;
    cfg.gfx_callbacks = {create_gfx, create_window, update_gfx};
    cfg.events_callbacks.vi_callback = vi_cb;
    cfg.error_handling_callbacks.message_box = msgbox;
    cfg.threads_callbacks.get_game_thread_name = tname;
    cfg.message_queue_control.requeue_timer = false;
    recomp::start_game(u8"aerogauge.n64.us", "");
    recomp::start(cfg);
    return 0;
}
