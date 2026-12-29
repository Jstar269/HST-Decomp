/* HSTMATCH module=hstp_trans_main.prx start=0x000c0c80 end=0x000c0d20 symbol=FUN_000c0c80 lang=c++ */
/* Clone of src/eboot/delete_slots_filtered_000bd704.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: loop index declared before the walking pointer (s-register order); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/member_host.h"

/* Deletes the owned object of every member slot (or only slot `which`; a negative value means all). */
extern "C" void FUN_000c0c80(MemberHost *self,int which)
{
  int i;
  OwnedObj *obj;
  
  i = 0;
  do {
    if ((self->slots[i] != 0) && ((which == i || (which < 0)))) {
      self->flags[i] = 0;
      obj = self->slots[i];
      if (obj != 0) {
        delete obj;
        self->slots[i] = 0;
      }
    }
    i = i + 1;
  } while (i < MEMBER_MAX);
}
