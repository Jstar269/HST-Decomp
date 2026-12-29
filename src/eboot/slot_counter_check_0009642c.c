/* HSTMATCH module=EBOOT.BIN start=0x0009642c end=0x00096588 symbol=FUN_0009642c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent (Claude Code, claude-opus-5-6): typed player list, settings and slot rows, real for loops over the slots, the active test as an inline helper; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/player_record.h"

typedef struct Settings {
  char pad00[0x45];
  u8 unk45;
} Settings;

extern PlayerList *DAT_003386b0;
extern u8 DAT_003386b8;
extern SlotWorld *DAT_00338af0;
extern Settings *DAT_00338b44;
extern SlotRow *FUN_000c4ba0(SlotWorld *, int);
extern void FUN_000c50c4(SlotWorld *);

/* The online flag is set and the player's own flag is clear. */
static inline int IsActive(const SlotPlayer *player)
{
  int active = DAT_003386b8 != 0;

  if (active)
    active = (player->unk1b4 != 0) ^ 1;
  return active;
}

/* Checks that every other slot holds the same byte as this player's own at the given entry, then bumps that byte
   in the rows of all active players. Returns 0 (after calling FUN_000c50c4) on the first disagreement. */
u32 FUN_0009642c(SlotPlayer *player, int entry)
{
  int ref;
  int n;
  int own;    /* index of the player; read again after each call */
  SlotRow *row;

  row = FUN_000c4ba0(DAT_00338af0, player->index);
  own = player->index;
  ref = row->counters[entry][own];
  if (DAT_00338b44->unk45 != 0)
    n = 2;
  else
    n = 4;
  for (int i = 0; i < n; i++) {
    if (i != own) {
      row = FUN_000c4ba0(DAT_00338af0, i);
      own = player->index;
      if (row->counters[entry][own] != ref) {
        FUN_000c50c4(DAT_00338af0);
        return 0;
      }
    }
  }
  for (int i = 0; i < n; i++) {
    if (IsActive(DAT_003386b0->players[i])) {
      row = FUN_000c4ba0(DAT_00338af0, i);
      row->counters[entry][player->index]++;
    }
  }
  return 1;
}
