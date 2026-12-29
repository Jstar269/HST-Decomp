/* HSTMATCH module=hstp_trans_main.prx start=0x0023e74c end=0x0023e834 symbol=FUN_0023e74c lang=c++ */
/* Clone of src/eboot/param_change_table_0022e64c.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): typed option rows and saved options; exact match verified; names and types await human review. */
#include "hst/online_history.h"
#include "hst/option_rows.h"

extern "C" Save *DAT_003ea8e8;
extern "C" int DAT_003f3648[15];

extern "C" bool FUN_0023e74c(OptionRows *p) {
    bool changed = false;
    int i = 0;
    Save::Options *g = &DAT_003ea8e8->options;
    int *prev = DAT_003f3648;
    for (; i < 15; i++) {
        int v = p->value[i];
        if (v != *prev) {
            switch (i) {
            case 0: g->unk00 = v != 0; changed = true; break;
            case 1: g->unk04 = v; changed = true; break;
            case 2: g->unk140 = v; changed = true; break;
            case 14: g->unk0c = v; changed = true; break;
            case 13: g->unk130 = v != 0; changed = true; break;
            case 8: g->unk134 = v; break;
            case 9: g->unk138 = 1 - v; break;
            }
        }
        *prev = p->value[i];
        prev++;
    }
    return changed;
}
