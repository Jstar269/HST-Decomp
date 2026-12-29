/* HSTMATCH module=hstp_trans_main.prx start=0x000eeaa8 end=0x000eeaf0 symbol=FUN_000eeaa8 lang=c++ */
/* Clone of src/eboot/delete_member_000e99d4.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (tool not recorded; delete of a member through its virtual destructor); exact match verified; names and types await human review. */
#include "hst/elem_owner.h"

/* Delete the owned member (if any) and clear the pointer. */
extern "C" void FUN_000eeaa8(ElemOwner *self)
{
  MemberObj *member = self->member;
  if (member != 0) {
    delete member;
    self->member = 0;
  }
}
