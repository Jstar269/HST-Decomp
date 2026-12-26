/* HSTMATCH module=EBOOT.BIN start=0x00111178 end=0x00112674 symbol=FUN_00111178 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* One frame of a tiled background: the first tile scrolls by one dot per frame over two tiles, the others follow it as a grid of seven rows of six. */
#include "hst/progress_frame.h"

struct TilePane {
    char pad00[0x10];
    FramePart **sprites;        /* 0x10 */
    int count;                  /* 0x14 */
    char pad18[0x28 - 0x18];
    int ticks;                  /* 0x28 */

    FramePart *&At(unsigned i) { return sprites[i]; }
};

/* Puts a sprite at the right side of another one, centred on its height. */
static inline void PutBeside(FramePart *sprite, FramePart *other)
{
    sprite->SetPos(other->x1, other->y0 + (other->H() - sprite->H()) / 2);
}

/* Lines up a row of six from its first tile. */
#define LAY_ROW(first) \
    PutBeside(self->At(first + 1), self->At(first)); \
    PutBeside(self->At(first + 2), self->At(first + 1)); \
    PutBeside(self->At(first + 3), self->At(first + 2)); \
    PutBeside(self->At(first + 4), self->At(first + 3)); \
    PutBeside(self->At(first + 5), self->At(first + 4))

extern "C" void FUN_00111178(TilePane *self)
{
    int x = self->ticks % (self->At(0)->W() * 2) - self->At(0)->W() * 2;
    int y = self->ticks % (self->At(0)->H() * 2) - self->At(0)->H() * 2;
    self->At(0)->SetPos(x, y);
    LAY_ROW(0);
    self->At(6)->SetPos(self->At(0)->x0, self->At(0)->y1);
    LAY_ROW(6);
    self->At(12)->SetPos(self->At(6)->x0, self->At(6)->y1);
    LAY_ROW(12);
    self->At(18)->SetPos(self->At(12)->x0, self->At(12)->y1);
    LAY_ROW(18);
    self->At(24)->SetPos(self->At(18)->x0, self->At(18)->y1);
    LAY_ROW(24);
    self->At(30)->SetPos(self->At(24)->x0, self->At(24)->y1);
    LAY_ROW(30);
    self->At(36)->SetPos(self->At(30)->x0, self->At(30)->y1);
    LAY_ROW(36);
    self->ticks++;
}
