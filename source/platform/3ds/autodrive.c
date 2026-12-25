// Test builds only (-DAEROGAUGE_AUTODRIVE=ON): the game's own computer driver
// (func_800151E0) takes the player's car, so an unattended run can finish a
// race. RecompiledFuncs is compiled with func_8005C750 (the player's control
// callback, only ever called through the car's pointer) renamed.
#include "recomp.h"
void func_800151E0(uint8_t* rdram, recomp_context* ctx);
void func_8005C750(uint8_t* rdram, recomp_context* ctx) { func_800151E0(rdram, ctx); }
