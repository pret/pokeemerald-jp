#include "global.h"
#include <malloc.h>
#include <reent.h>

// JP retains these bytes separately from the graphics, after a gap filled with 0xFF.
static const u8 sEmpty3[0x38864] = {0};
static const u8 sUnused1[]       = {0x0D, 0x00, 0x58, 0x02};
static const u8 sEmpty4[0x1145]  = {0};
static const u8 sUnused2[]       = {0x02};
static const u8 sEmpty5[0x326E]  = {0};
static const u8 sUnused3[]       = {0x40};
static const u8 sEmpty6[0x13]    = {0};

// The original newlib initializers survive in the JP ROM. These addresses
// describe the original image and do not track the NOLOAD runtime objects.
#define ORIGINAL_REENT ((struct _reent *)0x0203CC30)

static const struct _reent sImpureData =
{
    ._stdin = &ORIGINAL_REENT->__sf[0],
    ._stdout = &ORIGINAL_REENT->__sf[1],
    ._stderr = &ORIGINAL_REENT->__sf[2],
    ._current_locale = (const char *)0x0890F158, // "C" in impure.o
    ._new = { ._reent = { ._rand_next = 1 } },
};

static struct _reent *const sImpurePtr = ORIGINAL_REENT;

static const int sMbCurMax = 1;
static const char sCTypeLocale[8] = "C";
static const char sLastCTypeLocale[8] = "C";

// Each empty malloc bin points back to itself in both directions.
#define BIN(i) (0x0203CF34 + 8 * (i))
#define IAV(i) BIN(i), BIN(i)

static const u32 sMallocAv[] =
{
    0, 0,
    IAV(0), IAV(1), IAV(2), IAV(3), IAV(4), IAV(5), IAV(6), IAV(7),
    IAV(8), IAV(9), IAV(10), IAV(11), IAV(12), IAV(13), IAV(14), IAV(15),
    IAV(16), IAV(17), IAV(18), IAV(19), IAV(20), IAV(21), IAV(22), IAV(23),
    IAV(24), IAV(25), IAV(26), IAV(27), IAV(28), IAV(29), IAV(30), IAV(31),
    IAV(32), IAV(33), IAV(34), IAV(35), IAV(36), IAV(37), IAV(38), IAV(39),
    IAV(40), IAV(41), IAV(42), IAV(43), IAV(44), IAV(45), IAV(46), IAV(47),
    IAV(48), IAV(49), IAV(50), IAV(51), IAV(52), IAV(53), IAV(54), IAV(55),
    IAV(56), IAV(57), IAV(58), IAV(59), IAV(60), IAV(61), IAV(62), IAV(63),
    IAV(64), IAV(65), IAV(66), IAV(67), IAV(68), IAV(69), IAV(70), IAV(71),
    IAV(72), IAV(73), IAV(74), IAV(75), IAV(76), IAV(77), IAV(78), IAV(79),
    IAV(80), IAV(81), IAV(82), IAV(83), IAV(84), IAV(85), IAV(86), IAV(87),
    IAV(88), IAV(89), IAV(90), IAV(91), IAV(92), IAV(93), IAV(94), IAV(95),
    IAV(96), IAV(97), IAV(98), IAV(99), IAV(100), IAV(101), IAV(102), IAV(103),
    IAV(104), IAV(105), IAV(106), IAV(107), IAV(108), IAV(109), IAV(110), IAV(111),
    IAV(112), IAV(113), IAV(114), IAV(115), IAV(116), IAV(117), IAV(118), IAV(119),
    IAV(120), IAV(121), IAV(122), IAV(123), IAV(124), IAV(125), IAV(126), IAV(127),
};

static const u32 sTrimThreshold = 128 * 1024;
static const u32 sTopPad = 0;
static const u32 sSbrkBase = -1;
static const u32 sMaxSbrkedMem = 0;
static const u32 sMaxTotalMem = 0;
static const struct mallinfo sCurrentMallinfo = {0};
