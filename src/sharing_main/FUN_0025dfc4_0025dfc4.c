/* HSTMATCH module=hstp_trans_main.prx start=0x0025dfc4 end=0x0025e058 symbol=FUN_0025dfc4 lang=c99 */
/* Clone of src/eboot/FUN_0024dd8c_0024dd8c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: used a signed nonnegative loop edge; readability pass; exact match verified; names and types await human review. */
#include "hst/aityaku_table.h"

/* Progress (0..1) of a value through the level it has reached; 1.0 once the top level is reached. */
float FUN_0025dfc4(float value,AityakuTable *table)
{
  bool found;
  int level;
  float base;
  float progress;
  
  progress = 0.0f;
  found = false;
  level = AITYAKU_LEVELS - 1;
  do {
    if (table->threshold[level] < value) {
      if (level == AITYAKU_LEVELS - 1) {
        progress = 1.0f;
        found = true;
      }
      else {
        base = table->threshold[level];
        found = true;
        progress = (value - base) / (table->threshold[level + 1] - base);
      }
      break;
    }
    level = level + -1;
  } while (level >= 0);
  if (!found) {
    progress = value / table->threshold[0];
  }
  return progress;
}
