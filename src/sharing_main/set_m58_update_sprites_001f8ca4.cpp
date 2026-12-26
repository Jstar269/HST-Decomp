/* HSTMATCH module=hstp_trans_main.prx start=0x001f8ca4 end=0x001f8d74 symbol=FUN_001f8ca4 lang=c++ */
/* Clone of src/eboot/set_m58_update_sprites_001eaa00.cpp (hstclone.py tag c025707): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: typed Holder/Panel/Sprite structs, unsigned loop over the 8 sprite pointers, `changed` bool materialised before the store (matching idiom: bool computed before the store, it gives retail's xor/sltu/beqz with the store in the slot); exact match verified; names and types await human review. */
#include "hst/overlay_parts.h"

extern MatchRules *DAT_003e1e84;
extern "C" void FUN_00108558(OverlayMark *);
extern "C" void FUN_00108dac(OverlayMarks *);

extern "C" void FUN_001f8ca4(OverlayMarksRef *h, int v) {
    bool changed = h->p->y != v;
    h->p->y = v;
    if (changed) {
        OverlayMarks *p = h->p;
        for (unsigned i = 0; i < 8; i++) {
            p->mark[i]->x = (float)p->x;
            p->mark[i]->y = (float)p->y;
            if (i == 2 && (DAT_003e1e84->doubles != 0) ^ 1)
                p->mark[i]->y = p->mark[i]->y - 14.0f;
            FUN_00108558(p->mark[i]);
        }
        FUN_00108dac(p);
    }
}
