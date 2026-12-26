/* HSTMATCH module=hstp_trans_main.prx start=0x000f70ac end=0x000f719c symbol=FUN_000f70ac lang=c++ */
/* Clone of src/eboot/layout_offsets_000f19e4.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/layout_offsets.h"

extern "C" float DAT_0037e5d8;
extern "C" void FUN_001151c4(int, int, int, int, int, int, int, int);

static inline void set_left(PaneRect *rect, short next)
{
    short old = rect->left;
    rect->left = next;
    short diff = next - old;
    rect->right += diff;
}

extern "C" void FUN_000f70ac(float f, OffsetLayout *o)
{
    float v = f * DAT_0037e5d8;
    o->unk80 = v;
    FUN_001151c4(o->unk6c, 0, 0, (int)(v + 51.0f), 13, 0, 0, 3);
    set_left(o->first, (short)(int)(o->unk70 + o->unk80 / 3.0f));
    set_left(o->second, (short)(int)(o->unk70 + (o->unk80 / 3.0f) * 2.0f));
}
