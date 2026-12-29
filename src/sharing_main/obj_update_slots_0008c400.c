/* HSTMATCH module=hstp_trans_main.prx start=0x0008c400 end=0x0008c498 symbol=FUN_0008c400 lang=c99 */
/* Clone of src/eboot/obj_update_slots_0008ad40.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a3/v10) corrected by an AI agent: the byte flag at +0x4c is unsigned char (lbu) and the loop counter is unsigned and indexes the slot table; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/play_flow.h"

extern u8 DAT_003e19f8;
extern u32 DAT_003e1e30;
extern void FUN_000982d4();

enum { COUNTDOWN_START = 0x708 }; /* initial value of the countdown when first armed */

/* Pass every non-empty slot on to the helper; the first time through, arm the object and start its countdown. */
void FUN_0008c400(PlayFlowObj *self)
{
  u32 i;

  if ((DAT_003e19f8 != 0) && (DAT_003e1e30 != 0)) {
    i = 0;
    do {
      if (self->slots[i] != 0) {
        FUN_000982d4(self->slots[i],self->unk5c,self->unk64);
      }
      i = i + 1;
    } while (i < PLAY_FLOW_SLOTS);
    if (self->armed == 0) {
      self->armed = 1;
      self->countdown = COUNTDOWN_START;
    }
  }
}
