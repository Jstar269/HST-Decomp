/* HSTMATCH module=EBOOT.BIN start=0x00096588 end=0x000966ac symbol=FUN_00096588 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a3) corrected by an AI agent (Codex, gpt-6.3-astra): checked record acceptance directly and stamped the online frame. The record is copied whole and then stamped, as in the twin src/sharing_main/store_record_flag_gated_000986c0.c, noted by an AI agent (Claude Code, claude-opus-5-6); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/player_record.h"
#include "hst/online_game.h"

extern u8 DAT_003386b8;
extern OnlineGame *DAT_00338af0;
extern s32 FUN_0009642c();
extern void FUN_000969c0();
extern SlotRow * FUN_000c4ba0();

/* Stores the record into the player's slot row (and mirrors it) when the player is active and FUN_0009642c accepts: a whole copy, then the
   last word gets the frame number of the game. */
void FUN_00096588(SlotPlayer *player, SlotRecord *src)
{
  int ok;
  SlotRow *row;
  SlotRecord *dst;

  ok = DAT_003386b8 != 0;
  if (ok) {
    ok = (player->unk1b4 != 0) ^ 1;
  }
  if (ok && DAT_00338af0 != 0 && FUN_0009642c(player, 0) != 0) {
    row = FUN_000c4ba0(DAT_00338af0,player->index);
    dst = &row->rec;
    dst->a = src->a;
    dst->b = src->b;
    dst->c0 = src->c0;
    dst->c1 = src->c1;
    dst->c2 = src->c2;
    dst->c3 = src->c3;
    dst->d0 = src->d0;
    dst->d1 = src->d1;
    dst->d2 = src->d2;
    dst->d3 = src->d3;
    dst->d4 = src->d4;
    dst->d4 = DAT_00338af0->frame;
    FUN_000969c0(row);
  }
}
