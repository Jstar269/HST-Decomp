/* HSTMATCH module=hstp_trans_main.prx start=0x001d4a00 end=0x001d4be0 symbol=FUN_001d4a00 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): drawing the panel is a member of the scene and of the panel (hst/scene_panel.h), shared with scene_panel_update_001d474c.cpp; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
#pragma inline_depth(8)
#include "hst/scene_panel.h"

extern "C" void FUN_001d474c(ScenePanelScene *self);

/* While a timed panel still runs the whole scene is drawn, afterwards the panel alone. */
extern "C" void FUN_001d4a00(ScenePanelScene *self)
{
    ScenePanel *panel = self->panel;
    bool waiting = panel->state == PANEL_TIMED && panel->tick < panel->limit;
    if (waiting) {
        FUN_001d474c(self);
        return;
    }
    self->DrawPanel();
}
