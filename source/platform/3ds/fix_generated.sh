#!/usr/bin/env bash
# Run after N64Recomp: renames the generated bodies of the functions that
# game_hooks_3ds.cpp wraps, so its versions take the game's calls, and adds
# rt64-3ds's preemption check at each function's start. Running it twice
# changes nothing.
set -euo pipefail
dir=${1:?usage: fix_generated.sh <RecompiledFuncs dir>}
for fn in func_80001CA0 func_80001E50 func_80065240; do
    grep -q "aerogauge_original_$fn" "$dir/funcs.h" && continue
    sed -i -E "s/^RECOMP_FUNC void $fn\(/RECOMP_FUNC void aerogauge_original_$fn(/" "$dir"/funcs_*.c
    sed -i -E "s/^(void )$fn(\(.*)$/&\n\1aerogauge_original_$fn\2/" "$dir/funcs.h"
done
for f in "$dir"/funcs_*.c; do
    grep -q "RT64_3DS_PREEMPT_CHECK" "$f" && continue
    perl -0pi -e 's/^(RECOMP_FUNC void \w+\(uint8_t\* RECOMP_RESTRICT rdram, recomp_context\* RECOMP_RESTRICT ctx\) \{\n)/$1    RT64_3DS_PREEMPT_CHECK(rdram)\n/mg' "$f"
done
