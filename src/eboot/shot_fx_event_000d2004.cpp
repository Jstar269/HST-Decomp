/* HSTMATCH module=EBOOT.BIN start=0x000d2004 end=0x000d25c8 symbol=FUN_000d2004 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Match event `event` for the shot effects: the start and the end of a point remove every effect, the others only stop
   the glow or the trail. Always returns 0. */
#include "hst/shot_fx.h"
#pragma inline_depth(8)

extern "C" {
extern unsigned char DAT_00338b04;
int FUN_0001342c();
void FUN_000d31d8(ShotFx *);
}

inline void Remove(FxObject *&p)
{
    if (p) {
        delete p;
        p = 0;
    }
}

template <class T> inline void RemoveAll(FxList<T> &list)
{
    for (int i = 0; i < list.count(); i++) {
        if (list[i]) {
            delete list[i];
            list[i] = 0;
        }
    }
    list.clear();
}

inline void Reset(ShotFx *self)
{
    if (self->lamp) {
        delete self->lamp;
        self->lamp = 0;
    }
    Remove(self->unk40);
    Remove(self->unk44);
    FUN_000d31d8(self);
    RemoveAll(self->rings);
    self->frames = 0;
    RemoveAll(self->hits);
    self->hitOn = 0;
    if (self->trail) {
        delete self->trail;
        self->trail = 0;
    }
    self->effectOn = 0;
    DAT_00338b04 = 0;
}

extern "C" int FUN_000d2004(ShotFx *self, int event)
{
    switch (event) {
    case 0:
    case 1:
        break;
    case 8:
        Reset(self);
        break;
    case 9:
    case 10:
        break;
    case 11:
        break;
    case 12:
        Reset(self);
        break;
    case 22:
    case 14:
        self->variant = FUN_0001342c() % 3;
        Reset(self);
        break;
    case 13:
        FUN_000d31d8(self);
        if (self->trail) {
            delete self->trail;
            self->trail = 0;
        }
        break;
    case 24:
        FUN_000d31d8(self);
        break;
    }
    return 0;
}
