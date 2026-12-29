/* HSTMATCH module=hstp_trans_main.prx start=0x002104c4 end=0x00210598 symbol=FUN_002104c4 lang=c99 */
/* Clone of src/eboot/sound_channel_reset_00201cf4.c (hstclone.py tag u4r4s): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the text of the EBOOT half with its shared types; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: corrected parameter types and orders for FUN_000953a8 and FUN_00095714; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/match_players.h"

extern void FUN_000938e0(Player *, int);
extern void FUN_000953a8(Player *, float);
extern void FUN_00095714(Player *, float, int);
extern void FUN_001361c0(float, Player *, u32, u8, u8, int, int);

/* Restores each present player's saved values (the counterpart of the setup in FUN_00210254). */
void FUN_002104c4(MatchPlayers *self)
{
  Player *player;

  player = self->p1;
  if (player != 0) {
    FUN_001361c0(-1.0f, player, self->saved20[0], self->saved28[0],
                 self->saved3c[0], 0, 1);
    FUN_000953a8(self->p1, self->saved2c[0]);
    FUN_00095714(self->p1, self->saved34[0], -1);
    FUN_000938e0(player, 0);
  }
  player = self->p2;
  if (player != 0) {
    FUN_001361c0(-1.0f, player, self->saved20[1], self->saved28[1],
                 self->saved3c[1], 0, 1);
    FUN_000953a8(self->p2, self->saved2c[1]);
    FUN_00095714(self->p2, self->saved34[1], -1);
    FUN_000938e0(player, 0);
  }
}
