/* HSTMATCH module=EBOOT.BIN start=0x002ab8fc end=0x002abb70 symbol=FUN_002ab8fc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); corrected by an AI agent (Claude Code, claude-opus-5-6): the save data and its history are the types of online_history.h, the enable call takes a bool, each part has one condition and one helper is gone; the four parts are typed once in a shared header, and their flag is set for the part that takes the input; exact match verified; names and types await human review. */
#include "hst/online_history.h"
#include "hst/vshistory_parts.h"

extern "C" {
extern int DAT_00300af4[];
extern Save *DAT_003415a8;
extern void *DAT_0034b354;
extern void FUN_0010b8cc(HistoryWidget *, int, int);
extern void FUN_00110a78(void *, const char *, int);
extern const char *FUN_001fea10(int, int, int);
extern void FUN_002a5680(CommonPanel *, int);
extern int FUN_002af274(History *);
}

static inline bool HasEntries(History *history) { return 0 < FUN_002af274(history); }

/* Sets the focus state (`val` nonzero = the top bar has the focus), switches the widgets of each part off or on, and marks
   the one part that takes the input. */
extern "C" void FUN_002ab8fc(HistoryScreen *self, unsigned char val)
{
    self->top_focus = val;
    bool b = !self->top_focus;
    CommonPanel *common = self->common;
    common->wd4->m1(b);
    common->active = !b;
    if (!b) {
        common->w60->m1(false);
        common->w64->m1(true);
        common->w68->m1(true);
        common->w6c->m1(true);
    } else {
        common->w60->m1(true);
    }
    FUN_002a5680(self->common, self->tab);

    b = (self->top_focus != 0) || (self->tab != 0);
    Page1 *page1 = self->page1;
    page1->menu->m1(b);
    page1->active = !b;
    if (!b) {
        HistoryMenu *menu = page1->menu;
        int v = menu->choice;
        FUN_0010b8cc(menu, v, 0);
        if (DAT_0034b354 != 0) {
            const char *u = FUN_001fea10(18, 49, DAT_00300af4[v]);
            FUN_00110a78(DAT_0034b354, u, 0);
        }
    }

    b = (self->top_focus != 0) || (self->tab != 1);
    Page2 *page2 = self->page2;
    bool list_enabled = b || !HasEntries(&DAT_003415a8->history);
    page2->list->m1(list_enabled);
    page2->active = !b;

    b = (self->top_focus != 0) || (self->tab != 2 && self->tab != 3);
    Page3 *page3 = self->page3;
    page3->selector->m1(b);
    page3->active = !b;
    if (!b) {
        FUN_0010b8cc(page3->selector, page3->unk30c8, 0);
    }
}
