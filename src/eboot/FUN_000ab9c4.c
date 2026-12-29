/* HSTMATCH module=EBOOT.BIN start=0x000ab9c4 end=0x000aba38 symbol=FUN_000ab9c4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: modeled the two copied values as Float4 floats; corrected by an AI agent (Claude Code, claude-opus-5-6): the kind of the throw is passed on, the callee has a prototype, and the game object is the Scene of hst/scene.h; exact match verified; names and types await human review. */
#include "hst/scene.h"
#include "hst/vec.h"

extern Scene *DAT_003386b0;
extern void FUN_0008f948(Ball *ball, const Float4 *pos, const Float4 *speed, int kind);

/* Throws the ball up from a position with a speed; the player itself is not used. */
void FUN_000ab9c4(void *player, const Float4 *pos, const Float4 *speed, int kind)
{
  Float4 from = *pos;
  Float4 with = *speed;
  FUN_0008f948(DAT_003386b0->ball, &from, &with, kind);
}
