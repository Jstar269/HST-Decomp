/* HSTMATCH module=hstp_trans_main.prx start=0x00044fa4 end=0x00045070 symbol=FUN_00044fa4 lang=c++ helpers=FUN_00042c40@0x00042c40-0x00042c6c */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. The local logger is placed by helpers=. */
#include "hst/vec_reserve.h"

struct AllocationHeader00044fa4 {
    int size;
};

struct Pool00044fa4;

extern "C" {
extern int DAT_003b9280;
extern Pool00044fa4 *DAT_003b927c;
extern const char DAT_00375690[];
extern const char DAT_00375848[];
extern const char DAT_003756c4[];
extern const char DAT_00375858[];
extern const char DAT_003758ac[];
int FUN_000e3ad4(Pool00044fa4 *pool, void *block);
static void FUN_00042c40(...) {}
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00042c40(DAT_00375690, txt, DAT_003756c4, line); for (;;) {} } } while (0)

extern "C" void FUN_00044fa4(void *, void *block)
{
    const AllocationHeader00044fa4 *header = static_cast<AllocationHeader00044fa4 *>(block) - 1;
    DAT_003b9280 -= header->size;
    HST_ASSERT(DAT_003b9280 >= 0, DAT_00375848, 2451);
    int result = FUN_000e3ad4(DAT_003b927c, block);
    if (result == -0x7fffff00) {
        FUN_00042c40(FUN_0000fe3c()->err, DAT_00375858, DAT_003b927c);
    } else if (result == -0x7ffffefd) {
        FUN_00042c40(FUN_0000fe3c()->err, DAT_003758ac, block);
    }
}
