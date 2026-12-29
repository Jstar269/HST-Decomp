/* HSTMATCH module=hstp_trans_main.prx start=0x000a9da8 end=0x000a9ec0 symbol=FUN_000a9da8 lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): compared vector depth differences against the adjusted bounds; corrected by an AI agent (Claude Code, claude-opus-5-6): compute both depth limits with one inline function. MATCH-PENDING matching idiom: a scale parameter that is always 1 keeps the multiplication; exact match verified; names and types await human review. */
#include "hst/vec.h"

extern unsigned char DAT_003ea460;
extern int DAT_003ea5c4;
extern int DAT_003ea5c8;
extern float DAT_003ea5d4;
extern float DAT_003ea5dc;
extern float FUN_0016e74c(void *, int);

/* Depth of `steps` steps from the base, moved back by `margin`; `scale` is always 1. */
static inline float DepthLimit(int steps, float margin, float scale)
{
  return DAT_003ea5dc * 0.01f + (DAT_003ea5d4 * 0.01f * (float)steps - margin) * scale;
}

int FUN_000a9da8(int unused, const Float4 *a, const Float4 *b, int index)
{
  float difference;
  float margin;

  difference = a->z - b->z;
  margin = FUN_0016e74c(&DAT_003ea460,index) * 0.01f;
  if (DepthLimit(DAT_003ea5c4, -margin, 1.0f) < difference) {
    return 0;
  }
  margin = FUN_0016e74c(&DAT_003ea460,index) * 0.01f;
  return !(DepthLimit(DAT_003ea5c8, margin, 1.0f) > difference);
}
