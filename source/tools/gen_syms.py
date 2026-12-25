#!/usr/bin/env python3
"""Generates config/aerogauge.syms.toml for N64Recomp from spimdisasm's
function list (main_funcs.csv) and n64sym's libultra names (n64sym.txt)."""
import csv
from pathlib import Path

HERE = Path(__file__).resolve().parent
TEXT_START, TEXT_END, ROM_START = 0x80000400, 0x8007BE00, 0x1000
LIB_START = 0x80064A10      # the first libultra object (sched.o) in the link
# exceptasm.s routines and other labels spimdisasm leaves inside a neighbour.
SPLITS = [0x800708B0, 0x80070E98, 0x800711A0]
# n64sym matches of tiny functions that belong to something else.
WRONG = {"MusPtrBankGetCurrent", "MusFxBankNumberOfEffects", "__rmonPanic"}
EXTRA = {
    0x8006E520: "osMotorStart",
    0x8006E6C0: "_MakeMotorData",
    0x8006F980: "viMgrMain",              # the VI manager's thread; the runtime has its own
    0x8006FCF0: "osViGetNextFramebuffer",
    0x80078C90: "__osPiGetAccess",
    0x80078CD4: "__osPiRelAccess",
}

names = dict(EXTRA)
for line in (HERE / "n64sym.txt").read_text().splitlines():
    addr, name = line.split()
    addr = int(addr, 16)
    if LIB_START <= addr < TEXT_END and "_text_" not in name and name not in WRONG:
        names.setdefault(addr, name)

funcs = []
for row in csv.DictReader(open(HERE / "main_funcs.csv")):
    start = int(row["address"], 16)
    end = start + int(row["length"], 16)
    if start >= TEXT_END:
        continue
    end = min(end, TEXT_END)
    cuts = [start] + [s for s in SPLITS if start < s < end] + [end]
    funcs += [(a, b - a) for a, b in zip(cuts, cuts[1:])]

out = ["[[section]]", 'name = ".main"', f"rom = 0x{ROM_START:08X}", f"vram = 0x{TEXT_START:08X}",
       f"size = 0x{TEXT_END - TEXT_START:X}", "", "functions = ["]
used = set()
for addr, size in funcs:
    name = names.get(addr, f"func_{addr:08X}")
    if name in used:
        name = f"{name}_{addr:08X}"
    used.add(name)
    out.append(f'    {{ name = "{name}", vram = 0x{addr:08X}, size = 0x{size:X} }},')
out.append("]")
(HERE.parent / "config" / "aerogauge.syms.toml").write_text("\n".join(out) + "\n")
missing = [f"{a:08X} {n}" for a, n in names.items() if a not in dict(funcs)]
print(f"{len(funcs)} functions, {len(names)} named; not at a function start: {missing}")
