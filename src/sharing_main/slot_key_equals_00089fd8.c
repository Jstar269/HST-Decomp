/* HSTMATCH module=hstp_trans_main.prx start=0x00089fd8 end=0x0008a034 symbol=FUN_00089fd8 lang=c99 */
/* Clone of src/eboot/slot_key_equals_00088880.c (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): read the flag of the current member through GetMember; exact match verified; names and types await human review. */
#include "hst/member_session.h"
#include "hst/net_slots.h"

extern unsigned char DAT_003e19f8;
extern MemberSession *DAT_003e1e04;

/* Returns whether `key` equals the key of the current slot (slot 0 when no slot is selected). */
int FUN_00089fd8(SlotOwner *owner, int key)
{
  SlotEnt *e;
  
  e = 0;
  if ((DAT_003e19f8 != 0) &&
      GetMember(DAT_003e1e04, DAT_003e1e04->found)->used != 0) {
    e = owner->slots[DAT_003e1e04->found];
  }
  if (e == 0) {
    e = owner->slots[0];
  }
  return key == e->key;
}
