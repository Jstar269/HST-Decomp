/* HSTMATCH module=hstp_trans_main.prx start=0x00169790 end=0x001697ec symbol=FUN_00169790 lang=c99 */
/* Clone of src/eboot/set_bit_flag_0015d1e8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: the shifted bit is a signed char local OR-ed into the byte field (seb/andi, no shift mask); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/profile_data.h"

extern ProfileData * FUN_0023ce60();

/* Sets flag bit index in the profile; indexes 0 and 2 also set a companion byte. */
void FUN_00169790(u32 index)
{
  ProfileData *profile;
  signed char mask;
  profile = FUN_0023ce60();
  mask = 1 << index;
  profile->flag_bits |= mask;
  if (index == 0) {
    profile->unk13c = 1;
  }
  else if (index == 2) {
    profile->unk13d = 1;
  }
}
