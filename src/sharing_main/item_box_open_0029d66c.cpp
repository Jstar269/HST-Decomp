/* HSTMATCH module=hstp_trans_main.prx start=0x0029d66c end=0x0029d8c0 symbol=FUN_0029d66c lang=c++ */
/* Clone of src/eboot/item_box_open_0028be78.cpp (hstclone.py tag r25b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8); exact match verified; names and types await human review. */
#include "hst/model_holder.h"
#include "hst/item_box.h"

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));
struct Mat4Rows {
    Vec4 r0, r1, r2, r3;
};
extern "C" {
extern ItemGame *DAT_003f344c;
extern char DAT_003eaad8[];
extern char DAT_003a7dec[];
int FUN_00014a40(char *);
void FUN_001c0984(void *, char *);
int FUN_0023cb4c(int, int, int, int);
void FUN_00055d60(Mat4Rows *, ModelHolder *, int);
void FUN_0029d9cc(int, ItemBox *, Vec4 *, float);
void FUN_0023ca18(int, int, int, int, int);
void FUN_001d5014(ItemGame *, int, int, int, int, int);
void FUN_0029baf0(char *);
void FUN_001d6314(ItemGame *, ItemActor *, int);
}
/* Opens the item box that belongs to the item, once. */
extern "C" int FUN_0029d66c(ItemBoxes *range, ItemActor *obj)
{
    int ret = 0;
    ItemGame *g = DAT_003f344c;
    int stage = g->stage + 1;
    int round = g->round + 1;
    ItemBox *p = range->begin;
    ItemBox *end = range->begin + range->count;
    while (IsNotEnd(p, end, Tag())) {
        if (p->stage == stage && p->round == round && p->code == obj->code && p->index == obj->index) {
            obj->m8(0, 0);
            if (FUN_00014a40(p->sound) != 0)
                FUN_001c0984(DAT_003eaad8, p->sound);
            float now;
            if (obj != 0) {
                ModelNode *n = obj->holder->node;
                if (n != 0)
                    now = n->item->value;
                else
                    now = 0.0f;
            } else
                now = 0.0f;
            bool ok = FUN_0023cb4c(DAT_003f344c->stage, DAT_003f344c->round, p->code % 100, p->index) != 1;
            if (!ok) {
                if (p->once == 1)
                    ok = !obj->opened;
            }
            if (ok) {
                Vec4 v;
                Mat4Rows buf;
                FUN_00055d60(&buf, obj->holder, obj->effect);
                v = buf.r3;
                FUN_0029d9cc(DAT_003f344c->itemLog, p, &v, now);
                FUN_0023ca18(DAT_003f344c->stage, DAT_003f344c->round, p->code % 100, p->index, 1);
                obj->opened = 1;
            } else {
                FUN_001d5014(DAT_003f344c, -1, -1, -1, (int)(6.0f + now), 0);
                FUN_0029baf0(DAT_003a7dec);
            }
            FUN_001d6314(DAT_003f344c, obj, 1);
            ret = 1;
            break;
        }
        p++;
    }
    return ret;
}
