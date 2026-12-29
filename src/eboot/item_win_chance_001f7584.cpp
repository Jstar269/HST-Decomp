/* HSTMATCH module=EBOOT.BIN start=0x001f7584 end=0x001f76e4 symbol=FUN_001f7584 lang=c++ rodata=0x002c9118 helpers=FUN_0013b394@0x0013b394-0x0013b868,FUN_001ef3f8@0x001ef3f8-0x001ef424 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x0013b394 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
#include "hst/ground_dim.h"

extern "C" {
extern const char DAT_002eeb48[];       /* "dani=%d\n" */
extern const char DAT_002eeb54[];       /* "WinRate=%f\n" */
extern const char DAT_002eeb60[];       /* "24/(dani+1 + 8)=%f\n" */
extern const char DAT_002eeb74[];       /* "75/per=%f\n" */
void FUN_0013b394(DimGround *self) { DimStep(self); }
static void FUN_001ef3f8(...) {}
}

/* Chance in 1/10000 that an item is won: the more points the player has and the higher the grade, the lower; mode picks the factor. */
extern "C" int FUN_001f7584(int total, int dani, int mode)
{
    float byGrade = 24.0f / (float)(dani + 9);
    float byTotal = 75.0f / (float)total;
    float rate = 1.0f;
    switch (mode) {
    case 0: rate = 0.1f; break;
    case 1: rate = 0.2f; break;
    case 2: rate = 0.3f; break;
    case 3: rate = 0.8f; break;
    case 4: rate = 1.0f; break;
    case 5: rate = 1.5f; break;
    }
    FUN_001ef3f8(DAT_002eeb48, dani);
    FUN_001ef3f8(DAT_002eeb54, rate);
    FUN_001ef3f8(DAT_002eeb60, byGrade);
    FUN_001ef3f8(DAT_002eeb74, byTotal);
    return (int)(10000.0f * (rate * (1.0f / (byGrade + byTotal))));
}
