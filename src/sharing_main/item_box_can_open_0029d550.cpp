/* HSTMATCH module=hstp_trans_main.prx start=0x0029d550 end=0x0029d66c symbol=FUN_0029d550 lang=c++ */
/* Reconstruction by an AI agent: port of item_box_can_open_0028bd5c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/model_holder.h"
#include "hst/item_box.h"

extern "C" {
extern ItemGame *DAT_003f344c;
int FUN_0023cb4c(int stage, int round, int kind, int index);
}

static inline ItemBox *EndOf(ItemBox *begin, int count) { return begin + count; }

/* Whether the item box of an actor can still be opened: it was not opened before, or it opens once in every match. */
extern "C" bool FUN_0029d550(ItemBoxes *range, ItemActor *obj)
{
    bool ok = false;
    int stage = DAT_003f344c->stage;
    int round = DAT_003f344c->round;
    int stageNumber = stage + 1;
    int roundNumber = round + 1;
    ItemBox *begin = range->begin;
    ItemBox *p = begin;
    while (IsNotEnd(p, EndOf(begin, range->count), Tag())) {
        if (p->stage == stageNumber && p->round == roundNumber && p->code == obj->code && p->index == obj->index) {
            ok = FUN_0023cb4c(stage, round, p->code % 100, p->index) != 1;
            if (!ok) {
                if (p->once == 1)
                    ok = !obj->opened;
            }
            break;
        }
        p++;
    }
    return ok;
}
