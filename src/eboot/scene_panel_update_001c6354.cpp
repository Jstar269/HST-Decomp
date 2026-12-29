/* HSTMATCH module=EBOOT.BIN start=0x001c6354 end=0x001c6600 symbol=FUN_001c6354 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): drawing the panel is a member of the scene and of the panel (hst/scene_panel.h), shared with FUN_001c6608.cpp; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/scene_panel.h"

/* Draws the active items, which a shown panel with its captured screen covers, and then the panel. */
extern "C" void FUN_001c6354(ScenePanelScene *self)
{
    ScenePanel *panel = self->panel;
    bool covered = panel->IsShown() && !panel->pending;
    if (!covered) {
        for (ScenePanelIter it = self->items.begin(); it != self->items.end(); ++it.mIt) {
            ScenePanelItem *item = *it.mIt;
            if (item->active) {
                bool open = item->v34() == 2;
                if (!open)
                    open = item->v34() == 3;
                if ((!open && item->v34() != 6) || self->notify)
                    item->v14();
            }
        }
    }
    self->DrawPanel();
}
