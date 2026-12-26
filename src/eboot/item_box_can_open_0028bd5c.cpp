/* HSTMATCH module=EBOOT.BIN start=0x0028bd5c end=0x0028be78 symbol=FUN_0028bd5c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/model_holder.h"
#include "hst/item_box.h"

extern "C" {
extern ItemGame *DAT_0034a114;
int FUN_0022cb40(int stage, int round, int kind, int index);
}

static inline ItemBox *EndOf(ItemBox *begin, int count) { return begin + count; }

/* Whether the item box of an actor can still be opened: it was not opened before, or it opens once in every match. */
extern "C" bool FUN_0028bd5c(ItemBoxes *range, ItemActor *obj)
{
    bool ok = false;
    int stage = DAT_0034a114->stage;
    int round = DAT_0034a114->round;
    int stageNumber = stage + 1;
    int roundNumber = round + 1;
    ItemBox *begin = range->begin;
    ItemBox *p = begin;
    while (IsNotEnd(p, EndOf(begin, range->count), Tag())) {
        if (p->stage == stageNumber && p->round == roundNumber && p->code == obj->code && p->index == obj->index) {
            ok = FUN_0022cb40(stage, round, p->code % 100, p->index) != 1;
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
