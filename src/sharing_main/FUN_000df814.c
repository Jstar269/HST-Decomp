/* HSTMATCH module=hstp_trans_main.prx start=0x000df814 end=0x000df888 symbol=FUN_000df814 lang=c99 */
/* Clone of src/eboot/FUN_000db7f4.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p128a) corrected by an AI agent: the two odd-address globals typed as bytes; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/rule_obj.h"

extern u8 DAT_003eabd3; /* points each side starts a game with */
extern u8 DAT_003eacf3;
extern u32 * FUN_000114c0();

/* Reset the running score (sets, games, points) and the server state. */
void FUN_000df814(RuleObj *self)
{
  FUN_000114c0((u32 *)self->resultGame,0,0x30);
  self->points[0] = (u32)DAT_003eabd3;
  self->games[0] = 0;
  self->sets[0] = 0;
  self->points[1] = (u32)DAT_003eacf3;
  self->games[1] = 0;
  self->sets[1] = 0;
  self->unk48 = 1;
  self->dir = 1;
  self->base = 0;
  self->server = 0;
  self->unk58 = 1;
  self->unk108 = 0;
}
