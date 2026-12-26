/* HSTMATCH module=hstp_trans_main.prx start=0x0020ae30 end=0x0020afdc symbol=FUN_0020ae30 lang=c++ */
/* Reconstruction by an AI agent: port of FUN_001fc718.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/part_holder.h"

/* Virtual interface of the parts (slot 1 is called after each mode change). */
struct VirtualPart {
    virtual void v0();
    virtual void v1();
};

extern "C" {
extern unsigned char DAT_003eaaf6;
extern void *DAT_003e1f64;
extern void *DAT_003daec4;
extern void FUN_000647e0(void *p, float f, int n);
extern void FUN_0010160c(void *p, int n);
extern void FUN_00105470(void *p, int n);
extern int FUN_00167c40();
extern void FUN_00167c4c(void *h, int a, int b, int c);
}

/* Switch the holder to a new mode and update its widgets accordingly. */
extern "C" void FUN_0020ae30(PartHolder *self, int mode)
{
    PartB *part;
    int v;
    int enabled;

    self->mode = mode;
    switch (mode) {
    case HOLDER_MODE_SYNC:
        enabled = self->enabled;
        part = self->partB;
        part->cur = 0;
        if (enabled != 0) {
            FUN_00105470(part->widget64, part->cur == 0);
            FUN_00105470(part->widget70, part->cur == 0);
            FUN_00105470(part->widget68, 1);
            FUN_00105470(part->widget74, 1);
        } else {
            FUN_00105470(part->widget64, 0);
            FUN_00105470(part->widget70, 0);
            FUN_00105470(part->widget68, 0);
            FUN_00105470(part->widget74, 0);
        }
        ((VirtualPart *)self->partB)->v1();
        break;
    case HOLDER_MODE_OFF:
        ((VirtualPart *)self->partC)->v1();
        break;
    case HOLDER_MODE_ON:
        v = FUN_00167c40();
        FUN_00167c4c(self->partD, v, DAT_003eaaf6 != 0, 1);
        ((VirtualPart *)self->partC)->v1();
        self->timer = 300;
        break;
    case HOLDER_MODE_SHOW:
        FUN_0010160c(DAT_003e1f64, 1);
        break;
    case HOLDER_MODE_HIDE:
        FUN_0010160c(DAT_003e1f64, 0);
        FUN_000647e0(DAT_003daec4, 65535.0f, 15);
        self->timer = 3;
        break;
    }
}
