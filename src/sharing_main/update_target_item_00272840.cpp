/* HSTMATCH module=hstp_trans_main.prx start=0x00272840 end=0x002729e4 symbol=FUN_00272840 lang=c++ */
/* Clone of src/eboot/update_target_item_00261a18.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the item is indexed and its object has its matrix as a second base; exact match verified; names and types await human review. */
#include "hst/target_items.h"

extern "C" {
extern const int DAT_002dadd8[];
extern const TargetMatrix DAT_002cc260;
void FUN_00105470(Target *, int);
void FUN_00108558(void *);
}

/* Moves one item (chosen through the index table) to the context's current position and resets its matrix. */
extern "C" void FUN_00272840(TargetCtx *ctx, int which)
{
    TargetItem *item = &ctx->items[DAT_002dadd8[which]];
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

    FUN_00105470(item->target, 0);
    item->view->v1(0);

    TargetObject *object = &item->object;
    SetMatrix(object, DAT_002cc260);
    FUN_00108558(&item->object);
}
