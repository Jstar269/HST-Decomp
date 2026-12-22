/* HSTMATCH module=EBOOT.BIN start=0x00267f24 end=0x00268454 symbol=FUN_00267f24 lang=c++ */
/* Hand-written reconstruction from the disassembly; exact match verified; names and types await human review. */
struct BillboardVector {
    float x, y, z, w;
    BillboardVector() {}
    BillboardVector(const BillboardVector &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));
#include "hst/mode_screen.h"
struct Item { BillboardVector origin, pos; int tick; void *anim; };
struct Group {
    char pad[0x4c];
    unsigned char on;
    char pad4d[3];
    Item **items;
    unsigned count;
    char pad58[4];
    float lo, hi;
    unsigned char hidden;
};
struct Ball { char pad[752]; BillboardVector pos; };
struct Game { char pad[136]; Ball *ball; };
extern "C" {
extern Game *DAT_003386b0;
extern ModeScreen *DAT_00338c20;
BillboardVector FUN_00022434(const BillboardVector &, const BillboardVector &);
float FUN_000224d8(const BillboardVector *, const BillboardVector *);
void FUN_000fb4d0(ModeScreen *, int, BillboardVector *);
}

#pragma opt_strength_reduction off
extern "C" void FUN_00267f24(Group *self)
{
    for (unsigned i = 0; i < self->count; ++i) {
        BillboardVector p = DAT_003386b0->ball->pos;
        p.y = 0.0f;
        BillboardVector d;
        d = FUN_00022434(self->items[i]->origin, p);
        float dist = FUN_000224d8(&d, &d);
        if (dist < 6.25f && self->items[i]->tick < 7) {
            BillboardVector left = self->items[i]->origin;
            BillboardVector right = self->items[i]->origin;
            left.x -= 0.5f;
            right.x += 0.5f;
            d = FUN_00022434(left, p);
            float dl = FUN_000224d8(&d, &d);
            d = FUN_00022434(right, p);
            float dr = FUN_000224d8(&d, &d);
            if (dl < dr) {
                if (self->items[i]->tick % 7 == 0 && dist > 0.25f) {
                    self->items[i]->pos.x -= 0.2f;
                    BillboardVector point = self->items[i]->pos;
                    point.y -= 1.2f;
                    if (self->on && !self->hidden)
                        FUN_000fb4d0(DAT_00338c20, 2, &point);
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
                        FUN_000fb4d0(DAT_00338c20, 2, &point);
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
