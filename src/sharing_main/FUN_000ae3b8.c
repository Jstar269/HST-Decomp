/* HSTMATCH module=hstp_trans_main.prx start=0x000ae3b8 end=0x000ae42c symbol=FUN_000ae3b8 lang=c99 */
/* Clone of src/eboot/FUN_000ab9c4.c (hstclone.py tag s10171846c1r1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the kind of the throw is passed on, the callee has a prototype, and the game object is the Scene of hst/scene.h; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: modeled the two copied values as Float4 floats; exact match verified; names and types await human review. */
#include "hst/scene.h"
#include "hst/vec.h"

extern Scene *DAT_003e19f0;
extern void FUN_00091548(Ball *ball, const Float4 *pos, const Float4 *speed, int kind);

/* Throws the ball up from a position with a speed; the player itself is not used. */
void FUN_000ae3b8(void *player, const Float4 *pos, const Float4 *speed, int kind)
{
  Float4 from = *pos;
  Float4 with = *speed;
  FUN_00091548(DAT_003e19f0->ball, &from, &with, kind);
}
