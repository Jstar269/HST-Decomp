/* HSTMATCH module=EBOOT.BIN start=0x00261a18 end=0x00261bbc symbol=FUN_00261a18 lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the item is indexed and its object has its matrix as a second base; exact match verified; names and types await human review. */
#include "hst/target_items.h"

extern "C" {
extern const int DAT_002ca818[];
extern const TargetMatrix DAT_002bc410;
void FUN_000ffb3c(Target *, int);
void FUN_00102c54(void *);
}

/* Moves one item (chosen through the index table) to the context's current position and resets its matrix. */
extern "C" void FUN_00261a18(TargetCtx *ctx, int which)
{
    TargetItem *item = &ctx->items[DAT_002ca818[which]];
    short vy = ctx->items[0].val_y;
    short vx = ctx->items[0].val_x;
    Target *t = item->target;
    short ox = t->x;
    short dx = vx - ox;
    t->x = vx;
    t->sum_x += dx;
    short oy = t->y;
    short dy = vy - oy;
    t->y = vy;
    t->sum_y += dy;

    item->view->fx = ctx->items[0].val_x;
    item->view->fy = ctx->items[0].val_y;

    FUN_000ffb3c(item->target, 0);
    item->view->v1(0);

    TargetObject *object = &item->object;
    SetMatrix(object, DAT_002bc410);
    FUN_00102c54(&item->object);
}
