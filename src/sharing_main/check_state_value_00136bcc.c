/* HSTMATCH module=hstp_trans_main.prx start=0x00136bcc end=0x00136c38 symbol=FUN_00136bcc lang=c99 */
/* Clone of src/eboot/check_state_value_0012b760.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: reordered the conditions and grouped the signed offset expression; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/avatar_obj.h"

extern u32 DAT_003e47f0;
extern u32 DAT_003e47f4;

struct AvatarSkel {
  char pad00[0xf0];
  int currentAnim;          /* 0xf0 */
};

/* Checks the skeleton's current animation against the avatar's selected one. */
bool FUN_00136bcc(Avatar *self)
{
  bool playing;
  int playingAnim;
  
  if (self->skel == 0) {
    playing = false;
  }
  else {
    playingAnim = self->skel->currentAnim;
    playing = false;
    if (self->unk334 >= 0) {
      if (playingAnim == self->unk334) {
        playing = playingAnim <= (int)DAT_003e47f4;
      }
    }
    else if (playingAnim == (int)DAT_003e47f0 +
        (self->unk354 + (int)self->unk364 * 2)) {
      playing = true;
    }
  }
  return playing;
}
