/* HSTMATCH module=hstp_trans_main.prx start=0x001251d8 end=0x0012524c symbol=FUN_001251d8 lang=c99 */
/* Clone of src/eboot/FUN_0011a004.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p1) corrected by an AI agent: readability pass (names, structs, constants); refined by hstperm.py random mutation (perm-p1/r00/f0475_001251d8_m03.c); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/track_slots.h"

extern u32 DAT_0037c440;
extern void FUN_0005ffd8();

void FUN_001251d8(TrackSlots *self)
{
  int index;
  
  if ((DAT_0037c440 & 0x800) != 0) {
    index = 0;
    do {
      if (self->active[index] != 0) {
        FUN_0005ffd8(self->handles[index],self->unkec);
      }
      index = index + 1;
    } while (index < TRACK_SLOT_COUNT);
  }
}
