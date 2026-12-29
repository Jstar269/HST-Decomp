/* HSTMATCH module=hstp_trans_main.prx start=0x00205bb0 end=0x00205d10 symbol=FUN_00205bb0 lang=c++ rodata=0x002d95b0 helpers=FUN_001469e0@0x001469e0-0x00146eb4,FUN_001fbc18@0x001fbc18-0x001fbc44 */
/* Reconstruction by an AI agent: port of item_win_chance_001f7584.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x001469e0 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
#include "hst/ground_dim.h"

extern "C" {
extern const char DAT_00396b58[];       /* "dani=%d\n" */
extern const char DAT_00396b64[];       /* "WinRate=%f\n" */
extern const char DAT_00396b70[];       /* "24/(dani+1 + 8)=%f\n" */
extern const char DAT_00396b84[];       /* "75/per=%f\n" */
void FUN_001469e0(DimGround *self) { DimStep(self); }
static void FUN_001fbc18(...) {}
}

/* Chance in 1/10000 that an item is won: the more points the player has and the higher the grade, the lower; mode picks the factor. */
extern "C" int FUN_00205bb0(int total, int dani, int mode)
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
    FUN_001fbc18(DAT_00396b58, dani);
    FUN_001fbc18(DAT_00396b64, rate);
    FUN_001fbc18(DAT_00396b70, byGrade);
    FUN_001fbc18(DAT_00396b84, byTotal);
    return (int)(10000.0f * (rate * (1.0f / (byGrade + byTotal))));
}
