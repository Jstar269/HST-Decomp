/* HSTMATCH module=hstp_trans_main.prx start=0x001f8bd4 end=0x001f8ca4 symbol=FUN_001f8bd4 lang=c++ */
/* Clone of src/eboot/set_m54_update_sprites_001ea930.cpp (hstclone.py tag c025707): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0); corrected by an AI agent (Claude Code, claude-opus-5-6): typed marks, the match rules asked for singles; exact match verified; names and types await human review. */
#include "hst/overlay_parts.h"

extern MatchRules *DAT_003e1e84;
extern "C" void FUN_00108558(OverlayMark *);
extern "C" void FUN_00108dac(OverlayMarks *);

/* The third mark sits higher when there is one player on each side. */
const float SINGLES_LIFT = 14.0f;

extern "C" void FUN_001f8bd4(OverlayMarksRef *h, int v) {
    bool changed = h->p->x != v;
    h->p->x = v;
    if (changed) {
        OverlayMarks *p = h->p;
        for (unsigned i = 0; i < OVERLAY_MARKS; i++) {
            p->mark[i]->x = (float)p->x;
            p->mark[i]->y = (float)p->y;
            if (i == 2 && DAT_003e1e84->IsSingles())
                p->mark[i]->y = p->mark[i]->y - SINGLES_LIFT;
            FUN_00108558(p->mark[i]);
        }
        FUN_00108dac(p);
    }
}
