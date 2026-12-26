/* HSTMATCH module=EBOOT.BIN start=0x001ea930 end=0x001eaa00 symbol=FUN_001ea930 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: typed Holder/Panel/Sprite structs, unsigned loop over the 8 sprite pointers, `changed` bool materialised before the store (matching idiom: bool computed before the store, it gives retail's xor/sltu/beqz with the store in the slot); exact match verified; names and types await human review. */
#include "hst/overlay_parts.h"

extern MatchRules *DAT_00338b44;
extern "C" void FUN_00102c54(OverlayMark *);
extern "C" void FUN_00103480(OverlayMarks *);

extern "C" void FUN_001ea930(OverlayMarksRef *h, int v) {
    bool changed = h->p->x != v;
    h->p->x = v;
    if (changed) {
        OverlayMarks *p = h->p;
        for (unsigned i = 0; i < 8; i++) {
            p->mark[i]->x = (float)p->x;
            p->mark[i]->y = (float)p->y;
            if (i == 2 && (DAT_00338b44->doubles != 0) ^ 1)
                p->mark[i]->y = p->mark[i]->y - 14.0f;
            FUN_00102c54(p->mark[i]);
        }
        FUN_00103480(p);
    }
}
