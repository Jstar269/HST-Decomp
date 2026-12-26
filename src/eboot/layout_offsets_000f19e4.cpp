/* HSTMATCH module=EBOOT.BIN start=0x000f19e4 end=0x000f1ad4 symbol=FUN_000f19e4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/layout_offsets.h"

extern "C" float DAT_002d7800;
extern "C" void FUN_0010e5b8(int, int, int, int, int, int, int, int);

static inline void set_left(PaneRect *rect, short next)
{
    short old = rect->left;
    rect->left = next;
    short diff = next - old;
    rect->right += diff;
}

extern "C" void FUN_000f19e4(float f, OffsetLayout *o)
{
    float v = f * DAT_002d7800;
    o->unk80 = v;
    FUN_0010e5b8(o->unk6c, 0, 0, (int)(v + 51.0f), 13, 0, 0, 3);
    set_left(o->first, (short)(int)(o->unk70 + o->unk80 / 3.0f));
    set_left(o->second, (short)(int)(o->unk70 + (o->unk80 / 3.0f) * 2.0f));
}
