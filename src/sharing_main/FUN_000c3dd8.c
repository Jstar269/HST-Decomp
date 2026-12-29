/* HSTMATCH module=hstp_trans_main.prx start=0x000c3dd8 end=0x000c3e58 symbol=FUN_000c3dd8 lang=c99 */
/* Clone of src/eboot/FUN_000c0738.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag q4) corrected by an AI agent: the flag global typed as a byte; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/data_pack.h"

extern u8 DAT_003b06d4;
extern u8 DAT_003e1e0c;
extern u32 DAT_003e1e10;
extern u32 * FUN_0001ec44();

/* Constructor: base init, then empty tables and mode 1. */
DataPack * FUN_000c3dd8(DataPack *self)
{
  FUN_0001ec44();
  self->vtable = &DAT_003b06d4;
  self->entries.data = 0;
  self->entries.size = 0;
  self->entries.cap = 0;
  self->items.data = 0;
  self->items.count = 0;
  self->items.cap = 0;
  self->mode = 1;
  self->unk40 = 0;
  self->unk694 = 0;
  DAT_003e1e0c = 0;
  DAT_003e1e10 = 0;
  self->unk44 = 0;
  self->table72c = 0;
  self->table76c = 0;
  self->unk788 = 0;
  self->unk78c = 0;
  return self;
}
