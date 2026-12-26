/* HSTMATCH module=hstp_trans_main.prx start=0x001114d8 end=0x0011173c symbol=FUN_001114d8 lang=c++ */
/* Reconstruction by an AI agent from src/eboot/quad_shift_0010b3cc.c and the disassembly (lane agy1224p5, Gemini 4 Neon, medium); MATCH-PENDING matching idiom: CheckSprite hands the loaded item through the check; exact match verified; names and types await human review. */
/* Moves the highlighted one of the three shown items with the cursor's swing, then sets the flags of all three. */
typedef unsigned char u8;

struct Quad {
    int key;
    short a;
    short b;
    short c;
    short d;
};

struct Obj {
    char pad0[0x10];
    Quad **quads;
    int quad_count;
    char pad1[0xd0 - 0x18];
    unsigned int f0d0;
    int f0d4;
    char pad2[0xec - 0xd8];
    short f0ec;
    short f0ee;
    char pad3[0x118 - 0xf0];
    int f118;
};

extern "C" {
extern u8 DAT_002d148c[];
extern u8 DAT_002d14a4[];
extern const char DAT_002d1384[];
extern const char DAT_002d1350[];
extern const char DAT_002d1344[];
void FUN_00110f4c(const char *, ...);
void FUN_00110f78(Obj *);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00110f4c(DAT_002d1384, text, DAT_002d1344, line); for (;;) {} } } while (0)

static inline Quad *CheckSprite(Obj *self, Quad *q, int sprite_index)
{
    HST_ASSERT(sprite_index >= 0 && sprite_index < self->quad_count, DAT_002d1350, 1014);
    return q;
}

static inline Quad *GetSpriteArr(Obj *self, Quad **arr, int sprite_index)
{
    HST_ASSERT(sprite_index >= 0 && sprite_index < self->quad_count, DAT_002d1350, 1014);
    return arr[(unsigned)sprite_index]; /* the array class takes an unsigned index */
}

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
    case 1:
        Shift(CheckSprite(self, cur, idx), x, self->f0ee + off - 19);
        break;
    case 2:
        Shift(GetSpriteArr(self, arr, idx + 2), x, self->f0ee - off + 19);
        break;
    case 0:
    default:
        Shift(GetSpriteArr(self, arr, idx + 1), x, self->f0ee);
        break;
    }
    FUN_00110f78(self);
}
