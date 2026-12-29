/* HSTMATCH module=EBOOT.BIN start=0x000c82c8 end=0x000c85f0 symbol=FUN_000c82c8 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a7) corrected by an AI agent (Claude Code, claude-opus-5-6): owned effects are typed, arrays are indexed, and the members are destroyed through their classes, whose layers give the repeated null tests; exact match verified; names and types await human review. */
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
extern u8 DAT_0030759c;
extern Host *DAT_003386b0;
void FUN_000006e8(void *, void (*)(void *, int));
void FUN_00000788(void *, void (*)(void *, int), int, int);
void FUN_000009e4(void *);
void FUN_00000a00(void *);
void FUN_0001f0f0(void *, int);
void FUN_00053718(void *, int);
void FUN_00055e48(void *, int);
void FUN_00056cb0(void *, int);
void FUN_00058fc0(EffectSel *, int);
void FUN_0005ba00(void *, int);
void FUN_0005f110(float, EffectSel *);
void FUN_00063e44(void *, int);
void FUN_000678a0(u32);
void FUN_0006eb04(void *, int);
void FUN_000c77a8(void *, int);
void FUN_000c7814(void *, int);
void FUN_000c7ed0(EffectScene *);
void FUN_000d5ca8(void *, int);
}

inline EffectObjVecBase::~EffectObjVecBase() { FUN_0006eb04(this, 0); }
inline EffectTree::~EffectTree() { FUN_000d5ca8(this, 0); }

/* Deleting destructor of the effect scene: release every owned object and array, then run the base destructor. */
extern "C" EffectScene *FUN_000c82c8(EffectScene *self, short flags)
{
    if (self != 0) {
        self->vtable = &DAT_0030759c;
        if (self->sel != 0) {
            self->unk1c4 = 0;
            self->unk1c8 = -1;
            EffectSel *sel = self->sel;
            if (sel != 0) {
                FUN_00058fc0(sel, -1);
                FUN_0005f110(0.0f, sel);
                sel->unkd0 = 0;
            }
        }
        if (DAT_003386b0 != 0)
            FUN_000678a0(DAT_003386b0->sub90->unk44);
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
            FUN_0005ba00(self->unk5c, 1);
            self->unk5c = 0;
        }
        if (self->unk70 != 0) {
            FUN_00063e44(self->unk70, 1);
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
            FUN_000006e8(self->table1d0, FUN_00056cb0);
            self->table1d0 = 0;
        }
        if (self->block1d4 != 0) {
            FUN_000009e4(self->block1d4);
            self->block1d4 = 0;
        }
        if (self->unk1dc != 0) {
            FUN_00055e48(self->unk1dc, 1);
            self->unk1dc = 0;
        }
        if (self->unk1d8 != 0) {
            FUN_00053718(self->unk1d8, 1);
            self->unk1d8 = 0;
        }
        if (self->sel != 0) {
            delete self->sel;
            self->sel = 0;
        }
        FUN_000c7ed0(self);
        self->map.~EffectMap();
        FUN_00000788(self->arr220, FUN_000c77a8, 0xc, 0x10);
        FUN_00000788(self->arr1e0, FUN_000c7814, 0x10, 4);
        self->objs.~EffectObjVec();
        FUN_0001f0f0(self, 0);
        if (flags > 0)
            FUN_00000a00(self);
    }
    return self;
}
