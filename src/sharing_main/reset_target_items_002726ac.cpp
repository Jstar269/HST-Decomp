/* HSTMATCH module=hstp_trans_main.prx start=0x002726ac end=0x00272840 symbol=FUN_002726ac lang=c++ */
/* Clone of src/eboot/reset_target_items_00261884.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): C++; the item's object has its matrix as a second base; exact match verified; names and types await human review. */
#include "hst/target_items.h"

extern "C" {
extern const TargetMatrix DAT_002cc260;
void FUN_00108558(void *);
}

/* Moves every item's target to the item's own value position and resets each item's matrix. */
extern "C" void FUN_002726ac(TargetCtx *ctx)
{
    for (unsigned int i = 0; i < TARGET_ITEM_COUNT; i++) {
        TargetItem *item = &ctx->items[i];
        short vy = item->val_y;
        short vx = item->val_x;
        Target *t = item->target;
        short ox = t->x;
        TargetObject *object = &item->object;
        short dx = vx - ox;
        t->x = vx;
        t->sum_x += dx;
        short oy = t->y;
        short dy = vy - oy;
        t->y = vy;
        t->sum_y += dy;

        item->view->fx = item->val_x;
        item->view->fy = item->val_y;

        SetMatrix(object, DAT_002cc260);

        item->object.r3.x = -240.0f;
        FUN_00108558(&item->object);
    }
    ctx->unk2d8 = 0;
}
