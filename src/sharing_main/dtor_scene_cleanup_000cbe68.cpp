/* HSTMATCH module=hstp_trans_main.prx start=0x000cbe68 end=0x000cc190 symbol=FUN_000cbe68 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/dtor_scene_cleanup_000c82c8.cpp, addresses substituted); corrected by an AI agent (Claude Code, claude-opus-5-6): owned effects are typed, arrays are indexed, and the members are destroyed through their classes, whose layers give the repeated null tests; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/effect_scene.h"

/* The game: one word of its sub-object is passed on at teardown. */
struct HostSub {
    char pad00[0x44];
    u32 unk44;                  /* 0x44 */
};
struct Host {
    char pad00[0x90];
    HostSub *sub90;             /* 0x90 */
};

extern "C" {
extern u8 DAT_003b0868;
extern Host *DAT_003e19f0;
void FUN_000006e8(void *, void (*)(void *, int));
void FUN_00000788(void *, void (*)(void *, int), int, int);
void FUN_000009e4(void *);
void FUN_00000a00(void *);
void FUN_0001ed28(void *, int);
void FUN_000541d8(void *, int);
void FUN_000569f4(void *, int);
void FUN_00057904(void *, int);
void FUN_00059ca4(EffectSel *, int);
void FUN_0005c688(void *, int);
void FUN_0005ff00(float, EffectSel *);
void FUN_00064d08(void *, int);
void FUN_00068cf4(u32);
void FUN_000702c4(void *, int);
void FUN_000cb288(void *, int);
void FUN_000cb2f4(void *, int);
void FUN_000cba70(EffectScene *);
void FUN_000d9998(void *, int);
}

inline EffectObjVecBase::~EffectObjVecBase() { FUN_000702c4(this, 0); }
inline EffectTree::~EffectTree() { FUN_000d9998(this, 0); }

/* Deleting destructor of the effect scene: release every owned object and array, then run the base destructor. */
extern "C" EffectScene *FUN_000cbe68(EffectScene *self, short flags)
{
    if (self != 0) {
        self->vtable = &DAT_003b0868;
        if (self->sel != 0) {
            self->unk1c4 = 0;
            self->unk1c8 = -1;
            EffectSel *sel = self->sel;
            if (sel != 0) {
                FUN_00059ca4(sel, -1);
                FUN_0005ff00(0.0f, sel);
                sel->unkd0 = 0;
            }
        }
        if (DAT_003e19f0 != 0)
            FUN_00068cf4(DAT_003e19f0->sub90->unk44);
        for (int i = 0; i < EFFECT_SLOT_COUNT; i++) {
            if (self->slotsA[i] != 0) {
                delete self->slotsA[i];
                self->slotsA[i] = 0;
            }
            if (self->slotsB[i] != 0) {
                delete self->slotsB[i];
                self->slotsB[i] = 0;
            }
        }
        if (self->unk5c != 0) {
            FUN_0005c688(self->unk5c, 1);
            self->unk5c = 0;
        }
        if (self->unk70 != 0) {
            FUN_00064d08(self->unk70, 1);
            self->unk70 = 0;
        }
        if (self->unk74 != 0) {
            delete self->unk74;
            self->unk74 = 0;
        }
        if (self->unk78 != 0) {
            delete self->unk78;
            self->unk78 = 0;
        }
        for (int i = 0; i < self->objs.size; i++) {
            if (self->objs[i] != 0) {
                delete self->objs[i];
                self->objs[i] = 0;
            }
        }
        self->objs.clear();
        if (self->table1d0 != 0) {
            FUN_000006e8(self->table1d0, FUN_00057904);
            self->table1d0 = 0;
        }
        if (self->block1d4 != 0) {
            FUN_000009e4(self->block1d4);
            self->block1d4 = 0;
        }
        if (self->unk1dc != 0) {
            FUN_000569f4(self->unk1dc, 1);
            self->unk1dc = 0;
        }
        if (self->unk1d8 != 0) {
            FUN_000541d8(self->unk1d8, 1);
            self->unk1d8 = 0;
        }
        if (self->sel != 0) {
            delete self->sel;
            self->sel = 0;
        }
        FUN_000cba70(self);
        self->map.~EffectMap();
        FUN_00000788(self->arr220, FUN_000cb288, 0xc, 0x10);
        FUN_00000788(self->arr1e0, FUN_000cb2f4, 0x10, 4);
        self->objs.~EffectObjVec();
        FUN_0001ed28(self, 0);
        if (flags > 0)
            FUN_00000a00(self);
    }
    return self;
}
