/* HSTMATCH module=hstp_trans_main.prx start=0x001d474c end=0x001d49f8 symbol=FUN_001d474c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): drawing the panel is a member of the scene and of the panel (hst/scene_panel.h), shared with FUN_001d4a00.cpp; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
#pragma inline_depth(8)
#include "hst/scene_panel.h"

/* Draws the active items, which a shown panel with its captured screen covers, and then the panel. */
extern "C" void FUN_001d474c(ScenePanelScene *self)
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
