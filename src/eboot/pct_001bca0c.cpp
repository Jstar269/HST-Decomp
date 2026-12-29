/* HSTMATCH module=EBOOT.BIN start=0x001bca0c end=0x001bcaa8 symbol=FUN_001bca0c lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: inlined float clamp helper with the upper bound test spelled !(v > hi) so MWCC emits c.ngt.s/bc1tl; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): the counters are added up in a loop over records, as 0x001bc13c and 0x001bcfb0 of the same file do, and this function asks for one record; exact match verified; names and types await human review. */
#include "hst/stat_record.h"

extern float DAT_002e9d50;
extern float DAT_002e9d54;

static inline float Clamp(float v, const float &lo, const float &hi)
{
  return v < lo ? lo : (!(v > hi) ? v : hi);
}

/* Percentage of two counters added up over `count` records, clamped to the two bounds; 0.0f when there is nothing to divide by. */
static inline float Percent(const StatRecord *rec, int count)
{
  int num = 0;
  int den = 0;
  for (int i = 0; i < count; i++, rec++) {
    num += rec->unk28;
    den += rec->unk2c;
  }
  if (den != 0) {
    return Clamp(100.0f * (float)num / (float)den, DAT_002e9d50, DAT_002e9d54);
  }
  return 0.0f;
}

/* The percentage of one record. */
extern "C" float FUN_001bca0c(StatRecord *rec)
{
  return Percent(rec, 1);
}
