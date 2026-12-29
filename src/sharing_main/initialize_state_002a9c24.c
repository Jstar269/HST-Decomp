/* HSTMATCH module=hstp_trans_main.prx start=0x002a9c24 end=0x002a9cf0 symbol=FUN_002a9c24 lang=c99 */
/* Clone of src/eboot/initialize_state_0029a9a0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: preserve the allocation result and assign the initialized result through one shared field store; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/net_adhoc.h"

extern int FUN_00000bcc();
extern u32 * FUN_00104d94();

/* Resets a MatchState and allocates its 0x14-byte sub-object. */
MatchState * FUN_002a9c24(MatchState *self)
{
  int mem;
  u32 obj;
  
  self->active = 0;
  self->unk4 = 0;
  self->ref = 0;
  self->handle = -1;
  self->unk10 = 0;
  self->unk14 = 1;
  self->unk15 = 1;
  self->unk16 = 0;
  self->unk17 = 0;
  self->unk18 = 0;
  self->obj1c = 0;
  self->unk7420 = 0;
  self->unke424 = 0;
  self->unk15828 = 0;
  self->unk1582c = 0;
  self->unk15830 = 0x7fffffff;
  self->unk15834 = 0;
  self->unk15838 = 0;
  mem = FUN_00000bcc(0x14);
  obj = mem;
  if (mem != 0)
    obj = (unsigned int)(FUN_00104d94(mem,0x40000));
  self->obj1c = (RefObj *)obj;
  return self;
}
