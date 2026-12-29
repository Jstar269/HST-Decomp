/* HSTMATCH module=EBOOT.BIN start=0x000a73e0 end=0x000a74f8 symbol=FUN_000a73e0 lang=c99 */
/* Clone of src/sharing_main/check_diff_bounds_000a9da8.c (hstclone.py tag u4r2e) corrected by an AI agent (Codex, gpt-6.3-astra): compared vector depth differences against the adjusted bounds; corrected by an AI agent (Claude Code, claude-opus-5-6): compute both depth limits with one inline function. MATCH-PENDING matching idiom: a scale parameter that is always 1 keeps the multiplication; exact match verified; names and types await human review. */
#include "hst/vec.h"

extern unsigned char DAT_00341120;
extern int DAT_00341284;
extern int DAT_00341288;
extern float DAT_00341294;
extern float DAT_0034129c;
extern float FUN_001621c0(void *, int);

/* Depth of `steps` steps from the base, moved back by `margin`; `scale` is always 1. */
static inline float DepthLimit(int steps, float margin, float scale)
{
  return DAT_0034129c * 0.01f + (DAT_00341294 * 0.01f * (float)steps - margin) * scale;
}

int FUN_000a73e0(int unused, const Float4 *a, const Float4 *b, int index)
{
  float difference;
  float margin;

  difference = a->z - b->z;
  margin = FUN_001621c0(&DAT_00341120,index) * 0.01f;
  if (DepthLimit(DAT_00341284, -margin, 1.0f) < difference) {
    return 0;
  }
  margin = FUN_001621c0(&DAT_00341120,index) * 0.01f;
  return !(DepthLimit(DAT_00341288, margin, 1.0f) > difference);
}
