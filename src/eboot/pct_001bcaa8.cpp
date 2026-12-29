/* HSTMATCH module=EBOOT.BIN start=0x001bcaa8 end=0x001bcb44 symbol=FUN_001bcaa8 lang=c++ */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): the counters are added up in a loop over records, as 0x001bc13c and 0x001bcfb0 of the same file do, and this function asks for one record; exact match verified; names and types await human review. */
#include "hst/stat_record.h"

extern float DAT_002e9d58;
extern float DAT_002e9d5c;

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
    num += rec->unk30;
    den += rec->unk34;
  }
  if (den != 0) {
    return Clamp(100.0f * (float)num / (float)den, DAT_002e9d58, DAT_002e9d5c);
  }
  return 0.0f;
}

/* The percentage of one record. */
extern "C" float FUN_001bcaa8(StatRecord *rec)
{
  return Percent(rec, 1);
}
