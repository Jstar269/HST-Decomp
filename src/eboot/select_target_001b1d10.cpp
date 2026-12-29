/* HSTMATCH module=EBOOT.BIN start=0x001b1d10 end=0x001b1e24 symbol=FUN_001b1d10 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag fm6 near miss, wip/select_target_001b1d10.cpp) corrected by an AI agent (Codex, GPT-6): pass the slot result directly by address after a successful load; corrected by an AI agent (Claude Code, claude-opus-5-6): load the definition in an inline function that returns its result; exact match verified; names and types await human review. */
#include "hst/slot_lookup.h"

extern "C" SlotDef DAT_002e5fe8[];
extern "C" int FUN_00014a40(int);
extern "C" void FUN_000628b4(void *, int, int);
extern "C" int FUN_00062b64(void *, int, int);
extern "C" void FUN_001b2218(SlotTable **, int *, int, int, int);

/* Loads definition `def_no` into its slot (court definitions are offset by the court sound index); -1 when the slot is empty. */
static inline int LoadDefinition(SlotTable **ctx, int def_no)
{
    SlotTable *table = *ctx;
    SlotDef *def = &DAT_002e5fe8[def_no];
    int idx = def->id;

    if (def_no >= DEF_COURT_FIRST && def_no <= DEF_COURT_LAST)
        idx += table->court_sound;
    bool ok = idx < SLOT_COUNT && table->slot[idx];
    if (!ok)
        return -1;
    if (!FUN_00014a40(def->name))
        FUN_000628b4(table->slot[idx], 0, 0);
    return FUN_00062b64(table->slot[idx], def->name, 0);
}

/* Load definition `def_no`; on success pass the result on. */
extern "C" int FUN_001b1d10(SlotTable **ctx, int def_no, int param_3, int param_4)
{
    int res = LoadDefinition(ctx, def_no);

    if (res >= 0)
        FUN_001b2218(ctx, &res, param_3, param_4, 0);
    return res;
}
