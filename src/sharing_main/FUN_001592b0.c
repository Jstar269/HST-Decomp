/* HSTMATCH module=hstp_trans_main.prx start=0x001592b0 end=0x00159324 symbol=FUN_001592b0 lang=c99 */
/* Clone of src/eboot/FUN_0014d788.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag q4) corrected by an AI agent: the 4-bit field extracted as (x >> 12) & 0xf; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/script_node.h"
#include "hst/stream_cursor.h"

extern u8 DAT_003b15f8;
extern u8 DAT_003b16d8;
extern u32 FUN_0015b028();
extern u16 FUN_0015b050();

/* Reads a set-variable command: 16-bit word (4-bit type, 12-bit index) then the 32-bit value. */
VarCmd * FUN_001592b0(VarCmd *self,StreamCursor *stream)
{
  u32 packed;
  u32 value;

  self->base.vtable = &DAT_003b16d8;
  self->base.unk04 = 0;
  self->base.vtable = &DAT_003b15f8;
  packed = FUN_0015b050(stream);
  self->type = (packed >> 0xc) & 0xf;
  self->index = packed & 0xfff;
  value = FUN_0015b028(stream);
  self->value.i = value;
  return self;
}
