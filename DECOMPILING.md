# Decompilation workflow

This document is the standard procedure for converting `asm/` to `src/` in
this repository.  The goal is a JP project whose architecture, variable
names, compile rules, and directory layout mirror
[pokeemerald](https://github.com/pret/pokeemerald) as closely as possible,
so that shared code can be reused and compared directly.

Follow this procedure for every conversion batch.  The verification step
at the end is mandatory and uses the same build the players use.

## 1. Build environment

Follow [INSTALL.md](INSTALL.md) to install agbcc and the required tools.
Then run the following commands from the project root:

	make -j16
	make compare

The authoritative tools for verification are:

* `make all` - builds the ROM from sources
* `make compare` - verifies the built ROM against `rom_jp.sha1` using
  `sha1sum` or `shasum`

Check symbol ownership, references and generated dependencies separately.
A matching ROM alone cannot establish that the source layout is correct.

### Data structure

The JP script-data span `[0x081DABAC, 0x0828D2F8)` uses the same eight
assembly owners and linker order as pokeemerald:

* `data/event_scripts.s`
* `data/battle_anim_scripts.s`
* `data/battle_scripts_1.s`
* `data/field_effect_scripts.s`
* `data/battle_scripts_2.s`
* `data/battle_ai_scripts.s`
* `data/contest_ai_scripts.s`
* `data/mystery_event_script_cmd_table.s`

`data/script_cmd_table.inc` and `data/specials.inc` define the JP script
command and Special tables. The build allocates each table once. The
same definitions provide command constants to the script macros.
These are reviewed source tables, not outputs to regenerate during a
normal build.

Map scripts and local text live in `data/maps/<Map>/scripts.inc`.
Shared scripts and text use `data/scripts/` and `data/text/`. The
explicit includes preserve JP physical order even when it differs
from US. Map JSON is the source for generated event, header and
connection includes. Edit the JSON and templates. Run `make generated`
to regenerate maps, layouts, constants and data headers without building
the ROM. A normal build generates them before dependency scanning.
`make clean-generated` removes these derived files.

Assembly text uses `tools/preproc` and `charmap.txt` to reproduce the
original game encoding. C text uses `_` or `__` according to the
object's actual terminator and padding bytes. Preserve JP control
sequences and line/page breaks; use the corresponding US text and
callers to select semantic names, never to replace JP bytes blindly.
Editable graphics use PNG/palette/tilemap inputs and the existing
`gbagfx`/`INCGFX` build chain.

Conversion requires both confirmed ownership and byte equality.
Keep unidentified ranges explicit until their references and data types
are known.
See [DECOMP_PROGRESS.md](DECOMP_PROGRESS.md) for current coverage and
remaining raw ranges; an existing file does not prove semantic review.

The linker places the EWRAM image at `0x08E00000` in ROM. The separate
block at `0x08F00000` comes from `src/unused_tail.c`. Its original purpose
is unknown.

## 2. Choosing a compilation unit

Use `ld_script.ld` and the JP link map to identify the next
contiguous group in ROM order. Compare its functions, callers, constants
and assets with the corresponding pokeemerald source. Check code and
read-only data independently. A shared filename alone does not prove
ownership. Keep literal pools and jump tables with their functions.

Restore file ownership before translating assembly. Keep existing C and
editable assets. For a confirmed range that still needs work, preserve
the current assembly or explicit data in its owning module. Leave an
unidentified range visible until its bounds and references are known.

See [DECOMP_PROGRESS.md](DECOMP_PROGRESS.md) for the address-based C
count, outstanding assembly and layout coverage.

## 3. Converting asm to C

For each function in the target asm file:

1. Disassemble/read the JP asm and identify the function's role.
2. Find the corresponding function in pokeemerald (`src/`).  Compare
   behavior, not just bytes: same call graph, same data flow, same
   control structure qualifies as "the same function" even if register
   allocation or a few instructions differ.
3. Copy/adapt the US C code into a JP `src/` file.  Prefer keeping the US
   variable names when they describe the same role. Keep JP behavior in
   the implementation. Use a different name only if the US name would
   misrepresent the JP function or data.
4. If the function is JP-only (no US counterpart), write it as JP-specific
   code following the naming conventions of the surrounding module.

### Special cases

* **libc/newlib functions**: use the installed agbcc archives directly.
  The Japanese ROM links the ARM monitor from `libc.a:syscalls.o`.
  The linker provides `end` at `mus_end` for `_sbrk` and aligns the end of
  `lib_rodata` to four bytes. Check the linked addresses and padding when
  changing toolchains. The BIOS wrappers come from `libagbsyscall.s`.
* **Flash / RTC / library-style calls** (`agb_flash*`, `siirtc`): they
  came from official libraries and match pokeemerald's split sources
  almost byte-for-byte; port them early.
* **Naked functions / inline asm**: keep the `__attribute__((naked))`
  body as inline asm inside the C file; the section must land at the same
  address, so keep it in the same `src/` object that ld_script references.

## 4. Wiring the new source into the build

The Makefile discovers source files through wildcards. Check the object
list and generated dependencies after moving a file. Keep source order
consistent with the JP object output. Use ordinary object inputs such as
`src/link.o(.text)` and `src/link.o(.rodata)` in `ld_script.ld`
and the appropriate RAM inputs in the symbol scripts. If assembly
interrupts a C unit, split at verified contiguous boundaries and merge
the parts when conversion allows it.

Update all callers, declarations and symbol maps together. Remove
superseded inputs, section attributes and temporary aliases. Keep the
asset generation rules consistent with the corresponding US module.

## 5. Verification (mandatory)

Verify the complete batch with a clean build:

	make clean
	make -j16
	make compare

`make compare` must print `pokeemerald_jp.gba: OK`.  If it fails:

* if you have the original Japanese ROM, use
  `cmp baserom_jp.gba pokeemerald_jp.gba` to locate the first differing byte
* check the corresponding input in the link map, then inspect the source,
  object layout, relocations and compiler output
* fix the cause and repeat the clean build

## 6. Committing

Commit a complete module or related group after a successful comparison.
Describe the verified range, ownership changes, remaining exceptions and
current progress. Count a file move separately from a conversion to C.
Push JP changes only to `origin` on `dev`.

## 7. Naming and matching rules

* Symbol names should follow pokeemerald's current names when the
  functions correspond (update `funcmap_*.txt` accordingly).
* When a JP function cannot be matched to US by address, match by mask
  bytes / behavior / surrounding call graph, and keep the JP name until
  a US equivalent is confirmed.
* Use `pokeemerald_jp.map` and the source to verify symbol ownership.
* Pure binary data extracted from the ROM must not be committed; only
  commit once it is split into real decompiled parts (`.bpp`, palettes,
  structs, etc.).
