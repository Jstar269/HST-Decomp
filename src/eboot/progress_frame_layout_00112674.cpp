/* HSTMATCH module=EBOOT.BIN start=0x00112674 end=0x00112c94 symbol=FUN_00112674 lang=c++ rodata=0x002c11a0 data=0x002d92b4 */
/* Hand-written reconstruction from the disassembly; exact match verified; names and types await human review. */
/* WakuForProgressBar::Layout: put the nine parts of the frame around the box (x, y, w, h). The corners keep their
   size, the edges are stretched between them. */
#include "hst/progress_frame.h"

extern "C" {
void FUN_00112c94(const char *, ...);
void FUN_000ffb3c(FramePart *, int);
}

#pragma opt_strength_reduction off
extern "C" void FUN_00112674(ProgressFrame *self, short x, short y, short w, short h, int order, int first, int n)
{
    if (self->sprites->count <= 0)
        FUN_00112c94("ERROR: WakuForProgressBar::Layout(): sprite not found.\n");
    for (int i = 0; i < n; ++i) {
        FUN_000ffb3c(self->sprites->Part(first + i), 0);
        self->sprites->Part(first + i)->order = order;
        switch (i) {
        case 0:
            self->sprites->Get(first)->SetPos(x, y);
            break;
        case 1: {
            FramePart *r = self->sprites->Get(first + 2);
            r->SetPos((x + w) - r->W(), y);
            break;
        }
        case 2:
            self->sprites->Get(first + 1)->x0 = self->sprites->Get(first)->x1;
            self->sprites->Get(first + 1)->x1 = self->sprites->Get(first + 2)->x0;
            self->sprites->Get(first + 1)->SetY(y);
            break;
        case 3: {
            FramePart *r = self->sprites->Get(first + 6);
            r->SetPos(x, (y + h) - r->H());
            break;
        }
        case 4: {
            FramePart *r = self->sprites->Get(first + 8);
            r->SetPos((x + w) - r->W(), (y + h) - r->H());
            break;
        }
        case 5: {
            self->sprites->Get(first + 7)->x0 = self->sprites->Get(first + 6)->x1;
            self->sprites->Get(first + 7)->x1 = self->sprites->Get(first + 8)->x0;
            FramePart *r = self->sprites->Get(first + 7);
            r->SetY((y + h) - r->H());
            break;
        }
        case 6:
            self->sprites->Get(first + 3)->SetX(x);
            self->sprites->Get(first + 3)->y0 = self->sprites->Get(first)->y1;
            self->sprites->Get(first + 3)->y1 = self->sprites->Get(first + 6)->y0;
            break;
        case 7: {
            FramePart *r = self->sprites->Get(first + 5);
            r->SetX((x + w) - r->W());
            self->sprites->Get(first + 5)->y0 = self->sprites->Get(first + 2)->y1;
            self->sprites->Get(first + 5)->y1 = self->sprites->Get(first + 8)->y0;
            break;
        }
        case 8:
            self->sprites->Get(first + 4)->x0 = self->sprites->Get(first + 3)->x1;
            self->sprites->Get(first + 4)->x1 = self->sprites->Get(first + 5)->x0;
            self->sprites->Get(first + 4)->y0 = self->sprites->Get(first + 3)->y0;
            self->sprites->Get(first + 4)->y1 = self->sprites->Get(first + 5)->y1;
            break;
        }
    }
}
