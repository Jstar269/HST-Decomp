/* HSTMATCH module=hstp_trans_main.prx start=0x00098564 end=0x000986c0 symbol=FUN_00098564 lang=c99 */
/* Reconstruction by an AI agent (port of src/eboot/slot_counter_check_0009642c.c, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): typed player list, settings and slot rows, real for loops over the slots, the active test as an inline helper; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/player_record.h"

typedef struct Settings {
  char pad00[0x45];
  u8 unk45;
} Settings;

extern PlayerList *DAT_003e19f0;
extern u8 DAT_003e19f8;
extern SlotWorld *DAT_003e1e30;
extern Settings *DAT_003e1e84;
extern SlotRow *FUN_000c8538(SlotWorld *, int);
extern void FUN_000c8b48(SlotWorld *);

/* The online flag is set and the player's own flag is clear. */
static inline int IsActive(const SlotPlayer *player)
{
  int active = DAT_003e19f8 != 0;

  if (active)
    active = (player->unk1b4 != 0) ^ 1;
  return active;
}

/* Checks that every other slot holds the same byte as this player's own at the given entry, then bumps that byte
   in the rows of all active players. Returns 0 (after calling FUN_000c8b48) on the first disagreement. */
u32 FUN_00098564(SlotPlayer *player, int entry)
{
  int ref;
  int n;
  int own;    /* index of the player; read again after each call */
  SlotRow *row;

  row = FUN_000c8538(DAT_003e1e30, player->index);
  own = player->index;
  ref = row->counters[entry][own];
  if (DAT_003e1e84->unk45 != 0)
    n = 2;
  else
    n = 4;
  for (int i = 0; i < n; i++) {
    if (i != own) {
      row = FUN_000c8538(DAT_003e1e30, i);
      own = player->index;
      if (row->counters[entry][own] != ref) {
        FUN_000c8b48(DAT_003e1e30);
        return 0;
      }
    }
  }
  for (int i = 0; i < n; i++) {
    if (IsActive(DAT_003e19f0->players[i])) {
      row = FUN_000c8538(DAT_003e1e30, i);
      row->counters[entry][player->index]++;
    }
  }
  return 1;
}
