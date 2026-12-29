/* HSTMATCH module=hstp_trans_main.prx start=0x002bb0b8 end=0x002bb32c symbol=FUN_002bb0b8 lang=c++ */
/* Clone of src/eboot/subobj_dispatch_002ab8fc.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the save data and its history are the types of online_history.h, the enable call takes a bool, each part has one condition and one helper is gone; the four parts are typed once in a shared header, and their flag is set for the part that takes the input; exact match verified; names and types await human review. */
#include "hst/online_history.h"
#include "hst/vshistory_parts.h"

extern "C" {
extern int DAT_003a9b90[];
extern Save *DAT_003ea8e8;
extern void *DAT_003f46a0;
extern void FUN_00111aa4(HistoryWidget *, int, int);
extern void FUN_0011988c(void *, const char *, int);
extern const char *FUN_0020d1e0(int, int, int);
extern void FUN_002b4e10(CommonPanel *, int);
extern int FUN_002beb30(History *);
}

static inline bool HasEntries(History *history) { return 0 < FUN_002beb30(history); }

/* Sets the focus state (`val` nonzero = the top bar has the focus), switches the widgets of each part off or on, and marks
   the one part that takes the input. */
extern "C" void FUN_002bb0b8(HistoryScreen *self, unsigned char val)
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
    FUN_002b4e10(self->common, self->tab);

    b = (self->top_focus != 0) || (self->tab != 0);
    Page1 *page1 = self->page1;
    page1->menu->m1(b);
    page1->active = !b;
    if (!b) {
        HistoryMenu *menu = page1->menu;
        int v = menu->choice;
        FUN_00111aa4(menu, v, 0);
        if (DAT_003f46a0 != 0) {
            const char *u = FUN_0020d1e0(18, 49, DAT_003a9b90[v]);
            FUN_0011988c(DAT_003f46a0, u, 0);
        }
    }

    b = (self->top_focus != 0) || (self->tab != 1);
    Page2 *page2 = self->page2;
    bool list_enabled = b || !HasEntries(&DAT_003ea8e8->history);
    page2->list->m1(list_enabled);
    page2->active = !b;

    b = (self->top_focus != 0) || (self->tab != 2 && self->tab != 3);
    Page3 *page3 = self->page3;
    page3->selector->m1(b);
    page3->active = !b;
    if (!b) {
        FUN_00111aa4(page3->selector, page3->unk30c8, 0);
    }
}
