/* HSTMATCH module=hstp_trans_main.prx start=0x00278ea0 end=0x002793d0 symbol=FUN_00278ea0 lang=c++ */
/* Clone of src/eboot/shake_billboards_00267f24.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/gallery.h"
#include "hst/mode_screen.h"
struct Ball { char pad[752]; BillboardVector pos; };
struct Game { char pad[136]; Ball *ball; };
extern "C" {
extern Game *DAT_003e19f0;
extern ModeScreen *DAT_003e1f60;
BillboardVector FUN_0002245c(const BillboardVector &, const BillboardVector &);
float FUN_00022500(const BillboardVector *, const BillboardVector *);
void FUN_00100c0c(ModeScreen *, int, BillboardVector *);
}

#pragma opt_strength_reduction off
extern "C" void FUN_00278ea0(Gallery *self)
{
    for (unsigned i = 0; i < self->items.size; ++i) {
        BillboardVector p = DAT_003e19f0->ball->pos;
        p.y = 0.0f;
        BillboardVector d;
        d = FUN_0002245c(self->items[i]->origin, p);
        float dist = FUN_00022500(&d, &d);
        if (dist < 6.25f && self->items[i]->tick < 7) {
            BillboardVector left = self->items[i]->origin;
            BillboardVector right = self->items[i]->origin;
            left.x -= 0.5f;
            right.x += 0.5f;
            d = FUN_0002245c(left, p);
            float dl = FUN_00022500(&d, &d);
            d = FUN_0002245c(right, p);
            float dr = FUN_00022500(&d, &d);
            if (dl < dr) {
                if (self->items[i]->tick % 7 == 0 && dist > 0.25f) {
                    self->items[i]->pos.x -= 0.2f;
                    BillboardVector point = self->items[i]->pos;
                    point.y -= 1.2f;
                    if (self->on && !self->hidden)
                        FUN_00100c0c(DAT_003e1f60, 2, &point);
                } else if (self->items[i]->tick % 7 == 1 && dist > 0.25f) {
                    self->items[i]->pos.x += 0.2f;
                } else if (self->items[i]->tick % 7 == 2 && dist > 0.25f) {
                    self->items[i]->pos.x -= 0.2f;
                } else if (self->items[i]->tick % 7 >= 3 || dist < 0.25f) {
                    self->items[i]->pos.x += 0.2f;
                }
                ++self->items[i]->tick;
            } else {
                if (self->items[i]->tick % 7 == 0 && dist > 0.25f) {
                    self->items[i]->pos.x += 0.2f;
                    BillboardVector point = self->items[i]->pos;
                    point.y -= 1.2f;
                    if (self->on && !self->hidden)
                        FUN_00100c0c(DAT_003e1f60, 2, &point);
                }
                if (self->items[i]->tick % 7 == 1 && dist > 0.25f) {
                    self->items[i]->pos.x -= 0.2f;
                } else if (self->items[i]->tick % 7 == 2 && dist > 0.25f) {
                    self->items[i]->pos.x += 0.2f;
                } else if (self->items[i]->tick % 7 >= 3 || dist < 0.25f) {
                    self->items[i]->pos.x -= 0.2f;
                }
                ++self->items[i]->tick;
            }
        }
    }
}
