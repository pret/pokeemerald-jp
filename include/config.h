#ifndef GUARD_CONFIG_H
#define GUARD_CONFIG_H

// JP retains AGBPrint and the allocator assertions. Other modules
// use the release configuration by default.
#define NDEBUG

#define JAPANESE

#ifdef ENGLISH
#define UNITS_IMPERIAL
#define CHAR_DEC_SEPARATOR CHAR_PERIOD // Period is used as a decimal separator only in the UK and the US.
#else
#define UNITS_METRIC
#define CHAR_DEC_SEPARATOR CHAR_COMMA
#endif

// Uncomment to fix some identified minor bugs
//#define BUGFIX

// Various undefined behavior bugs may or may not prevent compilation with
// newer compilers. So always fix them when using a modern compiler.
#if MODERN || defined(BUGFIX)
#ifndef UBFIX
#define UBFIX
#endif
#endif

// Use the optional C BIOS wrappers and reference gBattleTextboxTiles by symbol.
// Run make clean before switching between make and make NONMATCHING=1.
//#define NONMATCHING

#endif // GUARD_CONFIG_H
