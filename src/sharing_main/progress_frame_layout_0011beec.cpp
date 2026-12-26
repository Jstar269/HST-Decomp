/* HSTMATCH module=hstp_trans_main.prx start=0x0011beec end=0x0011cc90 symbol=FUN_0011beec lang=c++ rodata=0x002d1580 data=0x00380100 helpers=FUN_00110f4c@0x00110f4c-0x00110f78 */
/* Hand-written reconstruction: port of progress_frame_layout_00112674.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* WakuForProgressBar::Layout: put the nine parts of the frame around the box (x, y, w, h). The corners keep their
   size, the edges are stretched between them. */
#include "hst/progress_frame.h"

extern "C" {
static void FUN_00110f4c(...) {} /* the empty log function */
extern const char DAT_002d1384[];       /* "assertion ..." */
extern const char DAT_002d1350[];       /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d1344[];       /* file name */
void FUN_00105470(FramePart *, int);
}

/* Part number sprite_index of the frame, checked. */
#define HST_ASSERT(cond, line) \
    do { if (!(cond)) { FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, line); for (;;) {} } } while (0)

static inline FramePart *GetSprite(FrameSprites *sprites, int sprite_index)
{
    HST_ASSERT(sprite_index >= 0 && sprite_index < sprites->count, 1014);
    return sprites->Get(sprite_index);
}

#pragma opt_strength_reduction off
extern "C" void FUN_0011beec(ProgressFrame *self, short x, short y, short w, short h, int order, int first, int n)
{
    if (self->sprites->count <= 0)
        FUN_00110f4c("ERROR: WakuForProgressBar::Layout(): sprite not found.\n");
    for (int i = 0; i < n; ++i) {
        FUN_00105470(GetSprite(self->sprites, first + i), 0);
        GetSprite(self->sprites, first + i)->order = order;
        switch (i) {
        case 0:
            GetSprite(self->sprites, first)->SetPos(x, y);
            break;
        case 1: {
            GetSprite(self->sprites, first + 2)->SetPos((x + w) - self->sprites->Get(first + 2)->W(), y);
            break;
        }
        case 2:
            GetSprite(self->sprites, first + 1)->x0 = GetSprite(self->sprites, first)->x1;
            GetSprite(self->sprites, first + 1)->x1 = GetSprite(self->sprites, first + 2)->x0;
            GetSprite(self->sprites, first + 1)->SetY(y);
            break;
        case 3: {
            GetSprite(self->sprites, first + 6)->SetPos(x, (y + h) - self->sprites->Get(first + 6)->H());
            break;
        }
        case 4: {
            GetSprite(self->sprites, first + 8)->SetPos((x + w) - self->sprites->Get(first + 8)->W(), (y + h) - self->sprites->Get(first + 8)->H());
            break;
        }
        case 5: {
            GetSprite(self->sprites, first + 7)->x0 = GetSprite(self->sprites, first + 6)->x1;
            GetSprite(self->sprites, first + 7)->x1 = GetSprite(self->sprites, first + 8)->x0;
            GetSprite(self->sprites, first + 7)->SetY((y + h) - self->sprites->Get(first + 7)->H());
            break;
        }
        case 6:
            GetSprite(self->sprites, first + 3)->SetX(x);
            GetSprite(self->sprites, first + 3)->y0 = GetSprite(self->sprites, first)->y1;
            GetSprite(self->sprites, first + 3)->y1 = GetSprite(self->sprites, first + 6)->y0;
            break;
        case 7: {
            GetSprite(self->sprites, first + 5)->SetX((x + w) - self->sprites->Get(first + 5)->W());
            GetSprite(self->sprites, first + 5)->y0 = GetSprite(self->sprites, first + 2)->y1;
            GetSprite(self->sprites, first + 5)->y1 = GetSprite(self->sprites, first + 8)->y0;
            break;
        }
        case 8:
            GetSprite(self->sprites, first + 4)->x0 = GetSprite(self->sprites, first + 3)->x1;
            GetSprite(self->sprites, first + 4)->x1 = GetSprite(self->sprites, first + 5)->x0;
            GetSprite(self->sprites, first + 4)->y0 = GetSprite(self->sprites, first + 3)->y0;
            GetSprite(self->sprites, first + 4)->y1 = GetSprite(self->sprites, first + 5)->y1;
            break;
        }
    }
}
