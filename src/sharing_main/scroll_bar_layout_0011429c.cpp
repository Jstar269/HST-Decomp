/* HSTMATCH module=hstp_trans_main.prx start=0x0011429c end=0x00114c54 symbol=FUN_0011429c lang=c++ */
/* Reconstruction by an AI agent: port of scroll_bar_layout_0010dcf4.cpp from the other module, corrected by an AI agent (Claude Code, claude-opus-5-6): the two centred positions come from an inline Center, no casts in the calls; exact match verified; names and types await human review. */
/* Builds the eight sprites of a scroll bar from their records and lays them out: the first record gives the origin and
   the height, the arrows go to both ends, the rail and the knob are centred on the wider part. */
#define HST_SPRITE_ASSERT
#include "hst/scroll_bar.h"
extern "C" {
void FUN_00107008(ScrollBar *, SpriteRec *, int);
void FUN_001055d8(FramePart *);
}

inline int Max(int a, int b)
{
    return a < b ? b : a;
}

/* Where a part begins that is centred in the given width. */
inline short Center(int width, int part)
{
    return (width - part) / 2;
}

extern "C" void FUN_0011429c(ScrollBar *self, SpriteRec *src)
{
    SpriteRec buf[8];
    SpriteRec *dst = buf;
    SpriteRec *end = src + 8;

    for (; src < end; src++) {
        *dst = *src;
        dst++;
    }
    short x0 = buf[0].x0;
    short y0 = buf[0].y0;
    short height = buf[0].y1 - buf[0].y0;
    self->originX = x0;
    self->originY = y0;
    FUN_00107008(self, buf, 8);
    for (unsigned i = 0; i < 8; i++)
        FUN_001055d8(self->GetSprite(i));
    int ends = self->parts[7]->H() + self->parts[5]->H();
    int middle = self->parts[4]->H() + self->parts[3]->H();
    short full = Max(height, Max(ends, middle));
    short width = self->parts[6]->W();
    FramePart *arrow = self->parts[4];
    int arrowX = Center(width, arrow->W());
    int knobX = Center(width, self->parts[2]->W());
    self->Check(4);
    arrow->SetPos(arrowX, 0);
    self->GetSprite(3)->SetPos(self->GetSprite(4)->x0, full - self->parts[3]->H());
    self->GetSprite(7)->SetPos(0, self->parts[4]->H());
    self->GetSprite(5)->SetPos(0, full - (self->parts[4]->H() + self->parts[5]->H()));
    self->GetSprite(6)->SetX(0);
    self->GetSprite(6)->y0 = self->GetSprite(7)->y1;
    self->GetSprite(6)->y1 = self->GetSprite(5)->y0;
    self->GetSprite(2)->SetPos(knobX, self->GetSprite(7)->y0 + 1);
    self->GetSprite(0)->SetPos(self->GetSprite(2)->x0, self->GetSprite(5)->y0 - 1);
    self->GetSprite(1)->SetX(0);
    self->GetSprite(1)->y0 = self->GetSprite(2)->y1;
    self->GetSprite(1)->y1 = self->GetSprite(0)->y0;
    self->railTop = self->GetSprite(1)->y0;
    self->railLength = self->GetSprite(1)->y1 - self->GetSprite(1)->y0;
    self->unkd8 = 0;
    self->unkdc = 0;
    self->unke0 = 0;
    self->SetPos(0);
}
