/* HSTMATCH module=EBOOT.BIN start=0x000a72e8 end=0x000a73e0 symbol=FUN_000a72e8 lang=c99 */
/* Clone of src/sharing_main/calc_diff_ratio_000a9cb0.c (hstclone.py tag u4r2e): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared vector and player types in place of three private structs; exact match verified; names and types await human review. */
#include "hst/chara_player.h"
#include "hst/vec.h"

#define PERCENT 0.01f

extern float DAT_0034129c;
extern int FUN_000b3c68(CharaPlayer *self);
extern float FUN_001640d0(int chara, short *shape, int kind);
extern float FUN_00164290(int chara, short *shape);

/* Time in which the player covers the distance between two places along z, in steps of the first and the next reach. */
float FUN_000a72e8(CharaPlayer *self, const Float4 *from, const Float4 *to, int kind)
{
  float first;
  float next;
  float ratio;
  float distance;

  first = FUN_001640d0(FUN_000b3c68(self), self->chara, kind) * PERCENT;
  next = FUN_00164290(FUN_000b3c68(self), self->chara) * PERCENT;
  distance = from->z;
  distance -= to->z + DAT_0034129c * PERCENT;
  ratio = distance / first;
  if ((int)ratio != 0) {
    float sign = (float)((distance < 0.0f) ? -1 : 1);
    float step = -first + next;
    ratio = (distance + step * sign) / next;
  }
  return ratio;
}
