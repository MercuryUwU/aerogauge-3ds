// AeroGauge functions wrapped for the 3DS (fix_generated.sh renames the
// generated bodies).
//
// The audio thread (80001A54) builds one audio frame at each retrace message
// (80001CA0: info, last info) into one of two command lists, and hears of each
// finished task from the scheduler (80001E50). It never checks that the list
// it is about to fill was played: on the console the RSP always is that
// quick. Here a busy moment can deliver several retraces at once, and the
// third frame then overwrote a list still waiting to run. The garbled
// commands wrote samples over the game's memory, and the sound driver later
// looped forever on a broken list (about one start in four in Azahar).
// So a retrace that comes while both lists are still in flight is skipped.
//
// The scheduler's half of the same moment (80065240, libultra's __scSchedule):
// it notes waiting audio in one flag and clears it with each audio task it
// starts. When two wait, the second stayed until the next one was queued, and
// from then on every task ran a retrace late: both lists always in flight,
// every other frame skipped, a third of the sound missing. The flag is raised
// again while a task still waits.
#include <cstdint>
#include <cstdio>
#include "recomp.h"
#ifdef AEROGAUGE_AUDIO_TRACE
#include <chrono>
static unsigned long long osGetTime_ms() {
    return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() % 1000000000ull;
}
#endif

extern "C" void aerogauge_original_func_80001CA0(uint8_t* rdram, recomp_context* ctx);
extern "C" void aerogauge_original_func_80001E50(uint8_t* rdram, recomp_context* ctx);
extern "C" void aerogauge_original_func_80065240(uint8_t* rdram, recomp_context* ctx);

namespace {
// The three frame infos (AudioInfo*), and a mark kept in each one's padding
// after frameSamples: in RDRAM, so that save states carry it.
constexpr int32_t kInfos = (int32_t)0x8010A198;
constexpr int kInfoCount = 3;
constexpr int32_t kMarkOffset = 6;
constexpr uint16_t kInFlight = 0x5AA5;
#ifdef AEROGAUGE_AUDIO_TRACE
bool tracing = false;
#endif
}

extern "C" void func_80001CA0(uint8_t* rdram, recomp_context* ctx) {
    const gpr info = ctx->r4;
    int in_flight = 0;
    for (int i = 0; i < kInfoCount; i++) {
        if (MEM_HU(kMarkOffset, (gpr)MEM_W(i * 4, (gpr)kInfos)) == kInFlight) in_flight++;
    }
#ifdef AEROGAUGE_AUDIO_TRACE
    static int calls = 0;
    if (++calls > 300 && calls % 150 < 12) {
        std::fprintf(stderr, "atrace: b %d t%llu info %08X n %d ctr %d list %d marks %04X %04X %04X q %d sq %d %d\n", calls,
            (unsigned long long)osGetTime_ms(), (unsigned)info, in_flight, (int)MEM_W(0, (gpr)(int32_t)0x8007F554), (int)MEM_W(0, (gpr)(int32_t)0x8007F55C),
            MEM_HU(6, (gpr)MEM_W(0, (gpr)kInfos)), MEM_HU(6, (gpr)MEM_W(4, (gpr)kInfos)), MEM_HU(6, (gpr)MEM_W(8, (gpr)kInfos)),
            (int)MEM_W(8, (gpr)(int32_t)0x8010A358), (int)MEM_W(0x48, (gpr)(int32_t)0x801A8868), (int)MEM_W(0x80, (gpr)(int32_t)0x801A8868));
    }
    tracing = calls > 300 && calls % 150 < 13;
#endif
    if (in_flight >= 2) {
        static int logged = 0;
        if (logged < 20) {
            logged++;
            std::fprintf(stderr, "aerogauge: %d audio frames in flight, this retrace's skipped\n", in_flight);
        }
#ifndef AEROGAUGE_AUDIO_GUARD_LOG_ONLY
        ctx->r2 = 0;
        return;
#endif
    }
    // Marked before the call: it hands the task over, and its completion can
    // be back before the call returns.
    MEM_H(kMarkOffset, info) = (int16_t)kInFlight;
    aerogauge_original_func_80001CA0(rdram, ctx);
    if ((uint32_t)ctx->r2 == 0) MEM_H(kMarkOffset, info) = 0;     // no commands, no task
}

extern "C" void func_80001E50(uint8_t* rdram, recomp_context* ctx) {
#ifdef AEROGAUGE_AUDIO_TRACE
    if (tracing) std::fprintf(stderr, "atrace: done t%llu %08X\n", (unsigned long long)osGetTime_ms(), (unsigned)ctx->r4);
#endif
    MEM_H(kMarkOffset, ctx->r4) = 0;
    aerogauge_original_func_80001E50(rdram, ctx);
}

extern "C" void func_80065240(uint8_t* rdram, recomp_context* ctx) {
    constexpr int kAudioListHead = 0x264, kDoAudio = 0x280;     // in the scheduler (OSSched)
    const gpr sched = ctx->r4;
    aerogauge_original_func_80065240(rdram, ctx);
    if (MEM_W(kAudioListHead, sched) != 0) MEM_W(kDoAudio, sched) = 1;
}
