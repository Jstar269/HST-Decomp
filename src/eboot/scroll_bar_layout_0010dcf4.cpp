/* HSTMATCH module=EBOOT.BIN start=0x0010dcf4 end=0x0010e1d0 symbol=FUN_0010dcf4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Builds the eight sprites of a scroll bar from their records and lays them out: the first record gives the origin and
   the height, the arrows go to both ends, the rail and the knob are centred on the wider part. */
#include "hst/scroll_bar.h"

extern "C" {
void FUN_00101630(ScrollBar *, SpriteRec *, int);
void FUN_000ffca4(FramePart *);
}

inline int Max(int a, int b)
{
    return a < b ? b : a;
}

/* Only for the compiler: with the array read in the loop itself, the code comes out differently. */
static inline FramePart *Part(ScrollBar *bar, int index)
{
    return bar->parts[index];
}

extern "C" void FUN_0010dcf4(ScrollBar *self, SpriteRec *src)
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
    FUN_00101630(self, buf, 8);
    for (unsigned i = 0; i < 8; i++)
        FUN_000ffca4(Part(self, i));
    int ends = self->parts[7]->H() + self->parts[5]->H();
    int middle = self->parts[4]->H() + self->parts[3]->H();
    short full = Max(height, Max(ends, middle));
    short width = self->parts[6]->W();
    FramePart *arrow = self->At(4);
    short knobX = (width - self->parts[2]->W()) / 2;
    short arrowX = (width - arrow->W()) / 2;
    arrow->SetPos(arrowX, 0);
    self->parts[3]->SetPos(self->parts[4]->x0, full - self->parts[3]->H());
    self->parts[7]->SetPos(0, self->parts[4]->H());
    self->parts[5]->SetPos(0, full - (self->parts[4]->H() + self->parts[5]->H()));
    self->parts[6]->SetX(0);
    self->parts[6]->y0 = self->parts[7]->y1;
    self->parts[6]->y1 = self->parts[5]->y0;
    self->parts[2]->SetPos(knobX, self->parts[7]->y0 + 1);
    self->parts[0]->SetPos(self->parts[2]->x0, self->parts[5]->y0 - 1);
    self->parts[1]->SetX(0);
    self->parts[1]->y0 = self->parts[2]->y1;
    self->parts[1]->y1 = self->parts[0]->y0;
    self->railTop = self->parts[1]->y0;
    self->railLength = self->parts[1]->y1 - self->parts[1]->y0;
    self->unkd8 = 0;
    self->unkdc = 0;
    self->unke0 = 0;
    self->SetPos(0);
}
