/* HSTMATCH module=hstp_trans_main.prx start=0x001bfe84 end=0x001c0010 symbol=FUN_001bfe84 lang=c++ */
/* Reconstruction by an AI agent: port of select_target_f_001b1e24.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_00390e3c[];
extern const char DAT_00391284[];
extern const char DAT_00390e78[];
extern "C" void FUN_001bd5cc(const char *, ...);
#include "hst/slot_lookup.h"

extern "C" SlotDef DAT_0038d918[];
extern "C" int FUN_00014a40(int);
extern "C" void FUN_00063778(void *, int, int);
extern "C" int FUN_00063a28(void *, int, int);
extern "C" void FUN_001c02d4(SlotTable **, int *, int, float, float, float, float,
                             int, int, int);

/* Load the definition's name into slot `idx`; -1 when the slot is out of range or empty. */
static inline int Load(SlotTable *table, int idx, SlotDef *def)
{
    bool ok = idx < SLOT_COUNT && table->slot[idx];
    if (!ok)
        return -1;
    if (!FUN_00014a40(def->name))
        FUN_00063778(table->slot[idx], 0, 0);
    return FUN_00063a28(table->slot[idx], def->name, 0);
}

/* Like the plain selector, with four float arguments passed on to FUN_001c02d4. */
extern "C" int FUN_001bfe84(SlotTable **ctx, int def_no, int param_3,
                            float f1, float f2, float f3, float f4, int param_4)
{
    SlotTable *table = *ctx;
    if (!(def_no >= 0 && def_no < 117)) { FUN_001bd5cc(DAT_00390e3c, DAT_00391284, DAT_00390e78, 3160); for (;;) {} }
    SlotDef *def = &DAT_0038d918[def_no];
    int idx = def->id;
    int res;

    if (def_no >= DEF_COURT_FIRST && def_no <= DEF_COURT_LAST)
        idx += table->court_sound;
    res = Load(table, idx, def);
    if (res >= 0)
        FUN_001c02d4(ctx, &res, param_3, f1, f2, f3, f4, param_4, 0, 0);
    return res;
}
