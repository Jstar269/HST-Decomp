/* HSTMATCH module=hstp_trans_main.prx start=0x000982d4 end=0x0009834c symbol=FUN_000982d4 lang=c99 */
/* Clone of src/eboot/store_unless_flag_0009619c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: flag chain as int ok = (G != 0); if (ok) ok = (b != 0) ^ 1 (lbu/sltu/xori), callee result as int* indexed row[i+1] (offset-first addu); readability pass; exact match verified; names and types await human review. */
#include "hst/player_record.h"

extern unsigned char DAT_003e19f8;
extern int DAT_003e1e30;
extern int FUN_000c8538(int, int);

/* Stores a value into the player's slot row (at entry + 1) when the player is active. */
void FUN_000982d4(SlotPlayer *player, int entry, int value)
{
  int ok;

  ok = DAT_003e19f8 != 0;
  if (ok) {
    ok = (player->unk1b4 != 0) ^ 1;
  }
  if (ok && DAT_003e1e30 != 0) {
    int *row = (int *)FUN_000c8538(DAT_003e1e30, player->index);
    row[entry + 1] = value;
  }
}
