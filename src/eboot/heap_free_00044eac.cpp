/* HSTMATCH module=EBOOT.BIN start=0x00044eac end=0x00044f4c symbol=FUN_00044eac lang=c++ helpers=FUN_00042dd8@0x00042dd8-0x00042e04 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. The local logger is placed by helpers=. */
#include "hst/vec_reserve.h"

struct AllocationHeader00044eac {
    int size;
};

struct Pool00044eac;

extern "C" {
extern int DAT_0030ff80;
extern Pool00044eac *DAT_0030ff7c;
extern const char DAT_002d0110[];
extern const char DAT_002d0164[];
int FUN_000df8e8(Pool00044eac *pool, void *block);
static void FUN_00042dd8(...) {}
}

extern "C" void FUN_00044eac(void *, void *block)
{
    const AllocationHeader00044eac *header = static_cast<AllocationHeader00044eac *>(block) - 1;
    DAT_0030ff80 -= header->size;
    int result = FUN_000df8e8(DAT_0030ff7c, block);
    if (result == -0x7fffff00) {
        FUN_00042dd8(FUN_0000fe3c()->err, DAT_002d0110, DAT_0030ff7c);
    } else if (result == -0x7ffffefd) {
        FUN_00042dd8(FUN_0000fe3c()->err, DAT_002d0164, block);
    }
}

