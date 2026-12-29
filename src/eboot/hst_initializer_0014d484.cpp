/* HSTMATCH module=EBOOT.BIN start=0x0014d484 end=0x0014d53c symbol=FUN_0014d484 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent (Claude Code, claude-opus-5-6): the value slots are a list and the loop is a plain one, in C++; exact match verified; names and types await human review. */
#include "hst/script_node.h"
#include "hst/stream_cursor.h"

extern "C" {
extern u8 DAT_00308360;
extern u8 DAT_0030840c;
extern u32 FUN_0014f028(StreamCursor *);
extern u32 FUN_0014f03c(StreamCursor *);
extern u16 FUN_0014f050(StreamCursor *);
}

/* Constructor: reads the selector, the count and the values from the stream and clears the slots left over. */
extern "C" ValuesNode *FUN_0014d484(ValuesNode *self, StreamCursor *stream)
{
  self->base.vtable = &DAT_0030840c;
  self->base.unk04 = 0;
  self->base.vtable = &DAT_00308360;
  self->selector = FUN_0014f050(stream);
  self->count = FUN_0014f03c(stream);
  for (int i = 0; i < sizeof(self->values) / sizeof(self->values[0]); i++) {
    if (i < self->count) {
      self->values[i] = FUN_0014f028(stream);
    } else {
      self->values[i] = 0;
    }
  }
  return self;
}
