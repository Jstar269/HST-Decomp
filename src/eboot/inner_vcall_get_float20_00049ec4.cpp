/* HSTMATCH module=EBOOT.BIN start=0x00049ec4 end=0x00049f20 symbol=FUN_00049ec4 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag g1) corrected by an AI agent (Codex, gpt-6.3-astra): read the second matrix row by index; exact match verified; names and types await human review. */
#include "hst/player_slot.h"

struct Inner
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Mat4 *v4();
};

struct Outer
{
    Inner *inner;
    int pad04;
    int state;
    int pad0c;
    int pad10;
    int index;
};

extern "C" float FUN_00049ec4(Outer *self)
{
    if (self->state >= 0)
        return -self->inner->v4()[self->index].row[1].y;
    return -1.0f;
}
