/* HSTMATCH module=EBOOT.BIN start=0x000fa884 end=0x000fa98c symbol=FUN_000fa884 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); corrected by an AI agent (Codex, gpt-6.3-astra): the panel records walked directly; corrected by an AI agent (Claude Code, claude-opus-5-6): a plain loop over the records of the panel; the marker by its own type; exact match verified; names and types await human review. */
#include "hst/hud_scene.h"

extern "C" {
extern void FUN_000f3640(void *);
extern void FUN_000f6b0c(void *, int);
extern void FUN_001ec518(void *, int);
}

/* Reset the scene's state: restart the widgets, set the flag, hide the marker, clear the 16 panel records
   to their defaults and refresh the remaining parts. */
#pragma opt_unroll_loops off
extern "C" void FUN_000fa884(HudScene *self)
{
    FUN_000f3640(self->top);
    self->unk70->s1();
    self->unk6c->s1();
    self->unk74->s1();
    self->unk78->s1();
    *self->unk7c = 1;
    HudMarker *marker = self->marker;
    marker->hidden = 1;
    marker->x = -1.0f;
    HudPanel *panel = self->unk88;
    for (unsigned i = 0; i < HUD_REC_COUNT; i++) {
        panel->recs[i].unk0 = 0;
        panel->recs[i].unk4 = 0x10;
        panel->recs[i].unk8 = 0;
        panel->recs[i].unkc = -1;
        panel->recs[i].unk10 = 0;
        panel->recs[i].unk14 = 0;
        panel->recs[i].unk20 = 0;
        panel->recs[i].unk24 = 0;
        panel->recs[i].unk28 = 0;
        panel->recs[i].unk2c = 1.0f;
        panel->recs[i].unk30 = 0;
    }
    FUN_000f6b0c(self->unk8c, 0);
    FUN_000f6b0c(self->unk90, 0);
    FUN_001ec518(self->unk94, 1);
}
