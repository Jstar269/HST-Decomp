/* HSTMATCH module=hstp_trans_main.prx start=0x00158f6c end=0x00159024 symbol=FUN_00158f6c lang=c++ */
/* Clone of src/eboot/hst_initializer_0014d484.cpp (hstclone.py tag c21sn1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the value slots are a list and the loop is a plain one, in C++; exact match verified; names and types await human review. */
#include "hst/script_node.h"
#include "hst/stream_cursor.h"

extern "C" {
extern u8 DAT_003b162c;
extern u8 DAT_003b16d8;
extern u32 FUN_0015b028(StreamCursor *);
extern u32 FUN_0015b03c(StreamCursor *);
extern u16 FUN_0015b050(StreamCursor *);
}

/* Constructor: reads the selector, the count and the values from the stream and clears the slots left over. */
extern "C" ValuesNode *FUN_00158f6c(ValuesNode *self, StreamCursor *stream)
{
  self->base.vtable = &DAT_003b16d8;
  self->base.unk04 = 0;
  self->base.vtable = &DAT_003b162c;
  self->selector = FUN_0015b050(stream);
  self->count = FUN_0015b03c(stream);
  for (int i = 0; i < sizeof(self->values) / sizeof(self->values[0]); i++) {
    if (i < self->count) {
      self->values[i] = FUN_0015b028(stream);
    } else {
      self->values[i] = 0;
    }
  }
  return self;
}
