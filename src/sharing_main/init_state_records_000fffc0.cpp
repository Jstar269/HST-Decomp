/* HSTMATCH module=hstp_trans_main.prx start=0x000fffc0 end=0x001000c8 symbol=FUN_000fffc0 lang=c++ */
/* Clone of src/eboot/init_state_records_000fa884.cpp (hstclone.py tag c20s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): the panel records walked directly; corrected by an AI agent (Claude Code, claude-opus-5-6): a plain loop over the records of the panel; the marker by its own type; exact match verified; names and types await human review. */
#include "hst/hud_scene.h"

extern "C" {
extern void FUN_000f8d08(void *);
extern void FUN_000fc200(void *, int);
extern void FUN_001fa858(void *, int);
}

/* Reset the scene's state: restart the widgets, set the flag, hide the marker, clear the 16 panel records
   to their defaults and refresh the remaining parts. */
#pragma opt_unroll_loops off
extern "C" void FUN_000fffc0(HudScene *self)
{
    FUN_000f8d08(self->top);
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
    FUN_000fc200(self->unk8c, 0);
    FUN_000fc200(self->unk90, 0);
    FUN_001fa858(self->unk94, 1);
}
