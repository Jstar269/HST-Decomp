/* HSTMATCH module=hstp_trans_main.prx start=0x000a9cb0 end=0x000a9da8 symbol=FUN_000a9cb0 lang=c99 */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): the shared vector and player types in place of three private structs; exact match verified; names and types await human review. */
#include "hst/chara_player.h"
#include "hst/vec.h"

#define PERCENT 0.01f

extern float DAT_003ea5dc;
extern int FUN_000b6e80(CharaPlayer *self);
extern float FUN_00170860(int chara, short *shape, int kind);
extern float FUN_00170910(int chara, short *shape);

/* Time in which the player covers the distance between two places along z, in steps of the first and the next reach. */
float FUN_000a9cb0(CharaPlayer *self, const Float4 *from, const Float4 *to, int kind)
{
  float first;
  float next;
  float ratio;
  float distance;

  first = FUN_00170860(FUN_000b6e80(self), self->chara, kind) * PERCENT;
  next = FUN_00170910(FUN_000b6e80(self), self->chara) * PERCENT;
  distance = from->z;
  distance -= to->z + DAT_003ea5dc * PERCENT;
  ratio = distance / first;
  if ((int)ratio != 0) {
    float sign = (float)((distance < 0.0f) ? -1 : 1);
    float step = -first + next;
    ratio = (distance + step * sign) / next;
  }
  return ratio;
}
