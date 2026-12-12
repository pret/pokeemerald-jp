#include <limits.h>
#include <locale.h>
#include "../rom_init.h"

int __mb_cur_max = 1;
char lc_ctype[8] = "C";
char last_lc_ctype[8] = "C";

#define LIBC_LOCALE_INIT_DATA __attribute__((section(".rodata.libc_locale_init"), aligned(4)))

// JP retains these locale initial values separately from NOLOAD runtime storage.
static const int sMbCurMaxInit LIBC_LOCALE_INIT_DATA = 1;
static const char sCTypeLocaleInit[8] LIBC_LOCALE_INIT_DATA = "C";
static const char sLastCTypeLocaleInit[8] LIBC_LOCALE_INIT_DATA = "C";

LIBC_INIT_ASSERT(sizeof(int) == 4, LibcLocaleIntJpLayout);

#undef LIBC_LOCALE_INIT_DATA

#define LIBC_LOCALE_DATA __attribute__((section(".rodata.libc_locale_data"), aligned(4)))

extern const char gLocaleEmptyString[4];
extern const char gLocaleDecimalPoint[4];

const struct lconv gCLocale LIBC_LOCALE_DATA =
{
    (char *)gLocaleDecimalPoint,
    (char *)gLocaleEmptyString,
    (char *)gLocaleEmptyString,
    (char *)gLocaleEmptyString,
    (char *)gLocaleEmptyString,
    (char *)gLocaleEmptyString,
    (char *)gLocaleEmptyString,
    (char *)gLocaleEmptyString,
    (char *)gLocaleEmptyString,
    (char *)gLocaleEmptyString,
    CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX,
    CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX,
};

const char gLocaleEmptyString[4] LIBC_LOCALE_DATA = "";
const char gLocaleDecimalPoint[4] LIBC_LOCALE_DATA = ".";
const char gDefaultLocaleName[4] LIBC_LOCALE_DATA = "C";

LIBC_INIT_ASSERT(sizeof(struct lconv) == 48, LibcCLocaleJpLayout);
LIBC_INIT_ASSERT(CHAR_MAX == 255, LibcCLocaleCharMaxJpValue);

#undef LIBC_LOCALE_DATA

__attribute__((naked)) char *_setlocale_r(struct _reent *ptr, int category, const char *locale)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, r5, r6, lr}\n\t"
        "adds r5, r0, #0\n\t"
        "adds r6, r1, #0\n\t"
        "adds r4, r2, #0\n\t"
        "cmp r4, #0\n\t"
        "beq _0829A618\n\t"
        "ldr r1, _0829A60C\n\t"
        "adds r0, r4, #0\n\t"
        "bl strcmp\n\t"
        "cmp r0, #0\n\t"
        "beq _0829A614\n\t"
        "ldr r1, _0829A610\n\t"
        "adds r0, r4, #0\n\t"
        "bl strcmp\n\t"
        "cmp r0, #0\n\t"
        "beq _0829A614\n\t"
        "movs r0, #0\n\t"
        "b _0829A61A\n\t"
        ".align 2, 0\n\t"
        "_0829A60C: .4byte gDefaultLocaleName\n\t"
        "_0829A610: .4byte gLocaleEmptyString\n\t"
        "_0829A614:\n\t"
        "str r6, [r5, #0x30]\n\t"
        "str r4, [r5, #0x34]\n\t"
        "_0829A618:\n\t"
        "ldr r0, _0829A61C\n\t"
        "_0829A61A:\n\t"
        "pop {r4, r5, r6, pc}\n\t"
        ".align 2, 0\n\t"
        "_0829A61C: .4byte gDefaultLocaleName\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) struct lconv *_localeconv_r(struct _reent *ptr)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "ldr r0, _0829A624\n\t"
        "bx lr\n\t"
        ".align 2, 0\n\t"
        "_0829A624: .4byte gCLocale\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) char *setlocale(int category, const char *locale)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {lr}\n\t"
        "adds r3, r0, #0\n\t"
        "adds r2, r1, #0\n\t"
        "ldr r0, _0829A63C\n\t"
        "ldr r0, [r0]\n\t"
        "adds r1, r3, #0\n\t"
        "bl _setlocale_r\n\t"
        "pop {pc}\n\t"
        ".align 2, 0\n\t"
        "_0829A63C: .4byte _impure_ptr\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) struct lconv *localeconv(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {lr}\n\t"
        "ldr r0, _0829A64C\n\t"
        "ldr r0, [r0]\n\t"
        "bl _localeconv_r\n\t"
        "pop {pc}\n\t"
        ".align 2, 0\n\t"
        "_0829A64C: .4byte _impure_ptr\n\t"
        ".syntax divided\n\t"
    );
}
