/* HSTMATCH module=EBOOT.BIN start=0x001bcc84 end=0x001bcd64 symbol=FUN_001bcc84 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (EBOOT twin of src/sharing_main/clamped_pct_001caa6c.cpp: ratio of the fields at +0x44/+0x48 (num/den) clamped to [DAT_002e9d70, DAT_002e9d74], 0.0f when the divisor is 0, then 100 * ratio clamped to [DAT_002e9d78, DAT_002e9d7c]; the clamps are the const-reference Clamp of 0x113580); corrected by an AI agent (Claude Code, claude-opus-5-6): the counters are added up in a loop over records, as 0x001bc13c and 0x001bcfb0 of the same file do, and this function asks for one record; exact match verified; names and types await human review. */
#include "hst/stat_record.h"

extern float DAT_002e9d70;
extern float DAT_002e9d74;
extern float DAT_002e9d78;
extern float DAT_002e9d7c;

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
  return v < lo ? lo : (!(v > hi) ? v : hi);
}

/* Ratio of two counters added up over `count` records, clamped, then scaled to a percentage and clamped again. */
static inline float Percent(const StatRecord *rec, int count)
{
  int num = 0;
  int den = 0;
  for (int i = 0; i < count; i++, rec++) {
    num += rec->unk44;
    den += rec->unk48;
  }
  float ratio = 0.0f;
  if (den != 0)
    ratio = Clamp((float)num / (float)den, DAT_002e9d70, DAT_002e9d74);
  return Clamp(100.0f * ratio, DAT_002e9d78, DAT_002e9d7c);
}

/* The percentage of one record. */
extern "C" float FUN_001bcc84(StatRecord *rec)
{
  return Percent(rec, 1);
}
