/* HSTMATCH module=EBOOT.BIN start=0x00128910 end=0x00128970 symbol=FUN_00128910 lang=c99 */
/* Clone of src/sharing_main/update_mode_state_00133b80.c (hstclone.py tag u4r2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the velocity is a vector of floats, and the object is passed on; exact match verified; names and types await human review. MATCH-PENDING matching idiom: a switch with one case where an if would do. */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: used an ordered mode switch and unsigned flag test to preserve the clear/call paths; exact match verified; names and types await human review. */
#include "hst/avatar_move.h"

extern void FUN_0012883c(AvatarMove *self);

/* Adds gravity to the avatar, or stops it while unk220 is set and unk190 is not 0xb. */
void FUN_00128910(AvatarMove *self)
{
  switch (self->unk190) {
  case 0xb:
    FUN_0012883c(self);
    break;
  default:
    if (self->unk220 != 0) {
      self->velocity.x = 0.0f;
      self->velocity.y = 0.0f;
      self->velocity.z = 0.0f;
      self->velocity.w = 0.0f;
    } else {
      FUN_0012883c(self);
    }
    break;
  }
}
