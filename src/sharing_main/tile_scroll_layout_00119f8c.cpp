/* HSTMATCH module=hstp_trans_main.prx start=0x00119f8c end=0x0011be94 symbol=FUN_00119f8c lang=c++ helpers=SetPos__9FramePartFss@0x0011be94-0x0011bed8,H__9FramePartCFv@0x0011bed8-0x0011beec */
/* Reconstruction by an AI agent: port of tile_scroll_layout_00111178.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One frame of a tiled background: the first tile scrolls by one dot per frame over two tiles, the others follow it as a grid of seven rows of six. */
#include "hst/progress_frame.h"
#include "hst/sprite_assert.h"
#pragma inline_depth(2)

struct TilePane {
    char pad00[0x10];
    FramePart **sprites;        /* 0x10 */
    int count;                  /* 0x14 */
    char pad18[0x28 - 0x18];
    int ticks;                  /* 0x28 */

    FramePart *&At(unsigned i) { return sprites[i]; }
    FramePart *GetSprite(int sprite_index)
    {
        CHECK_SPRITE;
        return sprites[(unsigned)sprite_index];
    }
};

/* Puts a sprite at the right side of another one, centred on its height. */
static inline void PlaceBeside(FramePart *other, FramePart *sprite)
{
    sprite->SetPos(other->x1, other->y0 + (other->H() - sprite->H()) / 2);
}

static inline void PutBeside(FramePart *other, FramePart *sprite)
{
    PlaceBeside(other, sprite);
}

/* Lines up a row of six from its first tile. */
#define LAY_ROW(first) \
    PutBeside(self->GetSprite(first), self->GetSprite(first + 1)); \
    PutBeside(self->GetSprite(first + 1), self->GetSprite(first + 2)); \
    PutBeside(self->GetSprite(first + 2), self->GetSprite(first + 3)); \
    PutBeside(self->GetSprite(first + 3), self->GetSprite(first + 4)); \
    PutBeside(self->GetSprite(first + 4), self->GetSprite(first + 5))

extern "C" void FUN_00119f8c(TilePane *self)
{
    short x = self->ticks % (self->At(0)->W() * 2) - self->At(0)->W() * 2;
    short y = self->ticks % (self->At(0)->H() * 2) - self->At(0)->H() * 2;
    self->GetSprite(0)->SetPos(x, y);
    LAY_ROW(0);
    self->GetSprite(6)->SetPos(self->GetSprite(0)->x0, self->GetSprite(0)->y1);
    LAY_ROW(6);
    self->GetSprite(12)->SetPos(self->GetSprite(6)->x0, self->GetSprite(6)->y1);
    LAY_ROW(12);
    self->GetSprite(18)->SetPos(self->GetSprite(12)->x0, self->GetSprite(12)->y1);
    LAY_ROW(18);
    self->GetSprite(24)->SetPos(self->GetSprite(18)->x0, self->GetSprite(18)->y1);
    LAY_ROW(24);
    self->GetSprite(30)->SetPos(self->GetSprite(24)->x0, self->GetSprite(24)->y1);
    LAY_ROW(30);
    self->GetSprite(36)->SetPos(self->GetSprite(30)->x0, self->GetSprite(30)->y1);
    LAY_ROW(36);
    self->ticks++;
}
