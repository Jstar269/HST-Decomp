/* HSTMATCH module=hstp_trans_main.prx start=0x001c7a58 end=0x001c7ac0 symbol=FUN_001c7a58 lang=c++ */
/* Clone of src/eboot/clear_member_and_globals_001b9d10.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7) corrected by an AI agent: C++ virtual deleting-destructor call on the member (vptr at +4 via a 4-byte non-polymorphic base), typed global pointers; readability pass; exact match verified; names and types await human review. */
#include "hst/owned_member_obj.h"

struct VB_0 { int x; };
struct VC_0 : VB_0 { virtual ~VC_0(); };
struct Cell { char pad0[0xc]; int unkc; char pad10[0x52 - 0x10]; char unk52; };
extern Cell *DAT_003daec4;
extern Cell *DAT_003daec8;

/* Delete and clear the owned member, then clear a field pair in each of the two global cells. */
extern "C" void FUN_001c7a58(OwnedMemberObj *self)
{
  VC_0 *m = (VC_0 *)self->member;
  if (m != 0) {
    delete m;
    self->member = 0;
  }
  Cell *a = DAT_003daec4;
  a->unkc = 0;
  a->unk52 = 0;
  Cell *b = DAT_003daec8;
  b->unkc = 0;
  b->unk52 = 0;
}
