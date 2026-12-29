/* HSTMATCH module=EBOOT.BIN start=0x001c6608 end=0x001c67e8 symbol=FUN_001c6608 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): drawing the panel is a member of the scene and of the panel (hst/scene_panel.h), shared with scene_panel_update_001c6354.cpp; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/scene_panel.h"

extern "C" void FUN_001c6354(ScenePanelScene *self);

/* While a timed panel still runs the whole scene is drawn, afterwards the panel alone. */
extern "C" void FUN_001c6608(ScenePanelScene *self)
{
    ScenePanel *panel = self->panel;
    bool waiting = panel->state == PANEL_TIMED && panel->tick < panel->limit;
    if (waiting) {
        FUN_001c6354(self);
        return;
    }
    self->DrawPanel();
}
