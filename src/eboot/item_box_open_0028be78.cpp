/* HSTMATCH module=EBOOT.BIN start=0x0028be78 end=0x0028c0cc symbol=FUN_0028be78 lang=c++ */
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
extern ItemGame *DAT_0034a114;
extern char DAT_0034179c[];
extern char DAT_002fee78[];
int FUN_00014a40(char *);
void FUN_001b28f0(void *, char *);
int FUN_0022cb40(int, int, int, int);
void FUN_00055240(Mat4Rows *, ModelHolder *, int);
void FUN_0028c204(int, ItemBox *, Vec4 *, float);
void FUN_0022cb04(int, int, int, int, int);
void FUN_001c6bec(ItemGame *, int, int, int, int, int);
void FUN_0028c0cc(char *);
void FUN_001c7e80(ItemGame *, ItemActor *, int);
}
/* Opens the item box that belongs to the item, once. */
extern "C" int FUN_0028be78(ItemBoxes *range, ItemActor *obj)
{
    int ret = 0;
    ItemGame *g = DAT_0034a114;
    int stage = g->stage + 1;
    int round = g->round + 1;
    ItemBox *p = range->begin;
    ItemBox *end = range->begin + range->count;
    while (IsNotEnd(p, end, Tag())) {
        if (p->stage == stage && p->round == round && p->code == obj->code && p->index == obj->index) {
            obj->m8(0, 0);
            if (FUN_00014a40(p->sound) != 0)
                FUN_001b28f0(DAT_0034179c, p->sound);
            float now;
            if (obj != 0) {
                ModelNode *n = obj->holder->node;
                if (n != 0)
                    now = n->item->value;
                else
                    now = 0.0f;
            } else
                now = 0.0f;
            bool ok = FUN_0022cb40(DAT_0034a114->stage, DAT_0034a114->round, p->code % 100, p->index) != 1;
            if (!ok) {
                if (p->once == 1)
                    ok = !obj->opened;
            }
            if (ok) {
                Vec4 v;
                Mat4Rows buf;
                FUN_00055240(&buf, obj->holder, obj->effect);
                v = buf.r3;
                FUN_0028c204(DAT_0034a114->itemLog, p, &v, now);
                FUN_0022cb04(DAT_0034a114->stage, DAT_0034a114->round, p->code % 100, p->index, 1);
                obj->opened = 1;
            } else {
                FUN_001c6bec(DAT_0034a114, -1, -1, -1, (int)(6.0f + now), 0);
                FUN_0028c0cc(DAT_002fee78);
            }
            FUN_001c7e80(DAT_0034a114, obj, 1);
            ret = 1;
            break;
        }
        p++;
    }
    return ret;
}
