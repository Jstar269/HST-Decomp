/* HSTMATCH module=hstp_trans_main.prx start=0x001e4078 end=0x001e40e8 symbol=FUN_001e4078 lang=c99 */
/* Clone of src/eboot/call_skip_index_001d6288.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (compiled with strength reduction off: i*4 is multiplied in each pass); exact match verified; names and types await human review. */
#pragma opt_strength_reduction off

/* Object holding an array of item pointers and their count. */
typedef struct ItemArray { char pad00[0x10]; void **items; int count; } ItemArray;

extern void FUN_00105470();

/* Call FUN_00105470 on every item with a flag that is 0 only for the item at index skip. */
void FUN_001e4078(ItemArray *self,int skip)
{
  for (int i = 0; i < self->count; i++) {
    FUN_00105470(self->items[i], i != skip);
  }
}
