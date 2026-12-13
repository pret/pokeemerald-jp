# Decompilation workflow

This document is the standard procedure for converting `asm/` to `src/` in
this repository.  The goal is a JP project whose architecture, variable
names, compile rules, and directory layout mirror
[pokeemerald](https://github.com/pret/pokeemerald) as closely as possible,
so that shared code can be reused and compared directly.

Follow this procedure for every conversion batch.  The verification step
at the end is mandatory and uses the same build the players use.

## 1. Build environment

Set up once per machine (see [INSTALL.md](INSTALL.md)):

	sh setup.sh

If the environment is already prepared, skip setup and use the toolchain
directly:

	make -j$(nproc)
	make compare

The authoritative tools for verification are:

* `make all` - builds the ROM from sources
* `make compare` - `sha1sum -c rom_jp.sha1`, must print `OK`

These two are the *only* acceptance test.  Do not rely on checking a
single object or a single ROM range instead of the full build.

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
   variable names; rename only where the JP logic actually differs.
4. If the function is JP-only (no US counterpart), write it as JP-specific
   code and keep its JP name.

### Special cases

* **libc/newlib functions**: use the agbcc archive for the unchanged
  memory, string and malloc lock routines listed in `ld_script.ld`.
  Keep the JP implementations under `src/libc/` for the other members.
  Check every relocation, including initialized data and RAM references,
  before moving another member. In particular, the archive's `_sbrk`
  uses an unresolved `end` where the JP literal is `0x088BA568`.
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
	make -j$(nproc)
	make compare

`make compare` must print `pokeemerald_jp.gba: OK`.  If it fails:

* locate the first differing byte with `cmp baserom_jp.gba pokeemerald_jp.gba`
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
* `pokeemerald.sym` generation: use the map and check the actual source
  for anything the symbol table cannot express.
* Pure binary data extracted from the ROM must not be committed; only
  commit once it is split into real decompiled parts (`.bpp`, palettes,
  structs, etc.).
