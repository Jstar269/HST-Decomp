/* HSTMATCH module=hstp_trans_main.prx start=0x00133b80 end=0x00133be0 symbol=FUN_00133b80 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: used an ordered mode switch and unsigned flag test to preserve the clear/call paths; corrected by an AI agent (Claude Code, claude-opus-5-6): the velocity is a vector of floats, and the object is passed on; exact match verified; names and types await human review. MATCH-PENDING matching idiom: a switch with one case where an if would do. */
#include "hst/avatar_move.h"

extern void FUN_00133aac(AvatarMove *self);

/* Adds gravity to the avatar, or stops it while unk220 is set and unk190 is not 0xb. */
void FUN_00133b80(AvatarMove *self)
{
  switch (self->unk190) {
  case 0xb:
    FUN_00133aac(self);
    break;
  default:
    if (self->unk220 != 0) {
      self->velocity.x = 0.0f;
      self->velocity.y = 0.0f;
      self->velocity.z = 0.0f;
      self->velocity.w = 0.0f;
    } else {
      FUN_00133aac(self);
    }
    break;
  }
}
