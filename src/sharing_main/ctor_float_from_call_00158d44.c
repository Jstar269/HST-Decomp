/* HSTMATCH module=hstp_trans_main.prx start=0x00158d44 end=0x00158db8 symbol=FUN_00158d44 lang=c99 */
/* Clone of src/eboot/ctor_float_from_call_0014d25c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent: prototyped extern with unsigned result so the (float)unsigned conversion matches; readability pass; exact match verified; names and types await human review. */
#include "hst/script_node.h"
#include "hst/stream_cursor.h"

extern char DAT_003b16d8;
extern char DAT_003b1660;
extern unsigned FUN_0015b050(StreamCursor *stream);

/* Reads the float as an unsigned 16-bit value from the stream. */
FloatNode *FUN_00158d44(FloatNode *self, StreamCursor *stream)
{
    unsigned v;
    self->base.vtable = &DAT_003b16d8;
    self->base.unk04 = 0;
    self->base.vtable = &DAT_003b1660;
    v = FUN_0015b050(stream);
    self->value = (float)v;
    return self;
}
