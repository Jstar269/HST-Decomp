/* HSTMATCH module=EBOOT.BIN start=0x00096dac end=0x00096e18 symbol=FUN_00096dac lang=c99 */
/* Ghidra pseudocode (hstgen.py tag p1) corrected by an AI agent (Codex, gpt-6.3-astra): index the four players in PlayerList; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/player_record.h"

extern PlayerList * DAT_003386b0;
extern void FUN_00097110();

/* Calls FUN_00097110 on every player in the list. */
void FUN_00096dac(void)
{
  SlotPlayer *player;
  int i;

  if (DAT_003386b0 != 0) {
    i = 0;
    do {
      player = DAT_003386b0->players[i];
      if (player != 0) {
        FUN_00097110(player);
      }
      i = i + 1;
    } while (i < PLAYER_SLOTS);
  }
}
