/* HSTMATCH module=hstp_trans_main.prx start=0x000fcfa0 end=0x000fd044 symbol=FUN_000fcfa0 lang=c99 */
/* Clone of src/eboot/obj_ctor_flag_000f78ac.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a1/v0c) corrected by an AI agent: the if/else flag store is a single store of a bool local (r = DAT == 0x2a; if (r) r = f() != 0), callee returns int; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/member_owner.h"

extern u8 DAT_003b0a48;
extern u32 DAT_003f39a8;
extern u32 * FUN_0010873c();
extern int FUN_0023c334();

/* Constructor: base init, vtable, clears the owned members and sets the flag at 0x156. */
MemberOwner * FUN_000fcfa0(MemberOwner *self)
{
  int r;
  
  FUN_0010873c();
  self->vtable = &DAT_003b0a48;
  self->members[0] = 0;
  self->members[1] = 0;
  self->members[2] = 0;
  self->members[3] = 0;
  self->members[4] = 0;
  self->members[5] = 0;
  self->members[6] = 0;
  self->members[7] = 0;
  self->members[8] = 0;
  self->members[9] = 0;
  self->members[10] = 0;
  self->members[11] = 0;
  self->members[12] = 0;
  self->members[13] = 0;
  self->members[14] = 0;
  self->members[15] = 0;
  self->members[16] = 0;
  self->members[17] = 0;
  r = DAT_003f39a8 == 0x2a;
  if (r) {
    r = FUN_0023c334() != 0;
  }
  self->unk156 = r;
  return self;
}
