// Host functions AeroGauge needs beyond the runtime's. The recompilation is
// the original game only (no patches), so there is no desktop API here.
#include <cstdint>
#include "recomp.h"

extern "C" void recomp_syscall_handler(uint8_t*, recomp_context*, int32_t) {}

// libultra internals the recompiler leaves to the runtime (its ignored list)
// that the game's linked-in libultra still refers to. All of them belong to
// the Controller Pak and motor paths: no pak is reported, so they answer
// PFS_ERR_NOPACK (1) like an empty port.
#define NO_PAK(name) extern "C" void name(uint8_t*, recomp_context* ctx) { ctx->r2 = 1; }
NO_PAK(__osCheckPackId_recomp)
NO_PAK(__osContAddressCrc_recomp)
NO_PAK(__osContRamRead_recomp)
NO_PAK(__osContRamWrite_recomp)
NO_PAK(__osGetId_recomp)
NO_PAK(__osPfsRWInode_recomp)
NO_PAK(__osPfsSelectBank_recomp)
NO_PAK(__osRepairPackId_recomp)
#undef NO_PAK

// The 64DD's error interrupt handler (never called without a 64DD).
extern "C" void __osEnqueueThread_recomp(uint8_t*, recomp_context*) {}
extern "C" void __osPopThread_recomp(uint8_t*, recomp_context*) {}
