/* HSTMATCH module=EBOOT.BIN start=0x00261884 end=0x00261a18 symbol=FUN_00261884 lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): C++; the item's object has its matrix as a second base; exact match verified; names and types await human review. */
#include "hst/target_items.h"

extern "C" {
extern const TargetMatrix DAT_002bc410;
void FUN_00102c54(void *);
}

/* Moves every item's target to the item's own value position and resets each item's matrix. */
extern "C" void FUN_00261884(TargetCtx *ctx)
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

        SetMatrix(object, DAT_002bc410);

        item->object.r3.x = -240.0f;
        FUN_00102c54(&item->object);
    }
    ctx->unk2d8 = 0;
}
