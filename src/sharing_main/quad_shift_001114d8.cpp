/* HSTMATCH module=hstp_trans_main.prx start=0x001114d8 end=0x0011173c symbol=FUN_001114d8 lang=c++ */
/* Reconstruction by an AI agent from src/eboot/quad_shift_0010b3cc.c and the disassembly (lane agy1224p5, Gemini 4 Neon, medium); corrected by an AI agent (Claude Code, claude-opus-5-6): the sprites are read through checked members of the row; the highlighted one is fetched first and its index checked later; exact match verified; names and types await human review. MATCH-PENDING matching idiom: in case 1 the item is loaded before its index is checked, and `y` is a local only for the order. */
/* Moves the highlighted one of the three shown items with the cursor's swing, then sets the flags of all three. */
#include "hst/sprite_assert.h"

typedef unsigned char u8;

struct Quad {
    int key;
    short a;
    short b;
    short c;
    short d;
};

extern "C" {
extern u8 DAT_002d148c[];
extern u8 DAT_002d14a4[];
void FUN_00110f78(struct Obj *);
}

struct Obj {
    char pad0[0x10];
    Quad **quads;
    int count;
    char pad1[0xd0 - 0x18];
    unsigned int f0d0;
    int f0d4;
    char pad2[0xec - 0xd8];
    short f0ec;
    short f0ee;
    char pad3[0x118 - 0xf0];
    int f118;

    void Check(int sprite_index) const { CHECK_SPRITE; }
    Quad *&At(unsigned i) { return quads[i]; }
    Quad *GetSprite(int sprite_index)
    {
        CHECK_SPRITE;
        return At(sprite_index);
    }
};

static inline void Shift(Quad *q, short x, short y)
{
    short d;
    d = q->a;
    q->a = x;
    d = x - d;
    q->c = q->c + d;
    d = q->b;
    q->b = y;
    d = y - d;
    q->d = q->d + d;
}

extern "C" void FUN_001114d8(Obj *self)
{
    short off;
    short x;
    int idx;
    int mode;
    Quad **arr;
    Quad *cur;

    idx = self->f0d4;
    mode = self->f118;
    if (mode == 0)
        off = DAT_002d148c[self->f0d0 % 21];
    else
        off = DAT_002d14a4[self->f0d0 % 21];
    arr = self->quads;
    cur = arr[idx];
    x = self->f0ec - 10 + off;
    switch (mode) {
    case 1: {
        short y = self->f0ee + off - 19;
        self->Check(idx);
        Shift(cur, x, y);
        break;
    }
    case 2:
        Shift(self->GetSprite(idx + 2), x, self->f0ee - off + 19);
        break;
    case 0:
    default:
        Shift(self->GetSprite(idx + 1), x, self->f0ee);
        break;
    }
    FUN_00110f78(self);
}
