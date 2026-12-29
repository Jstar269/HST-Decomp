/* HSTMATCH module=hstp_trans_main.prx start=0x001ca92c end=0x001ca9c8 symbol=FUN_001ca92c lang=c++ */
/* Clone of src/eboot/pct_001bcb44.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the counters are added up in a loop over records, as in the EBOOT half; exact match verified; names and types await human review. */
#include "hst/stat_record.h"

extern float DAT_00391998;
extern float DAT_0039199c;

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
    num += rec->unk38;
    den += rec->unk3c;
  }
  if (den != 0) {
    return Clamp(100.0f * (float)num / (float)den, DAT_00391998, DAT_0039199c);
  }
  return 0.0f;
}

/* The percentage of one record. */
extern "C" float FUN_001ca92c(StatRecord *rec)
{
  return Percent(rec, 1);
}
