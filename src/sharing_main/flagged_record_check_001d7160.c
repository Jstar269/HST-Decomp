/* HSTMATCH module=hstp_trans_main.prx start=0x001d7160 end=0x001d725c symbol=FUN_001d7160 lang=c99 */
/* Clone of src/eboot/flagged_record_check_001c8ccc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: one result variable that the loop sets to 0 and leaves with `break`, no else branch (earlier early `return 0` and `else { r = 0; }` forms moved the joins); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

/* Global object whose word at 0x1324 is a table handed to the value lookup. */
typedef struct ValueHost {
  char pad0000[0x1324];
  u32 values;               /* 0x1324 */
} ValueHost;

/* Record returned by the indexed lookup: a flag byte and two shorts. */
typedef struct FlagRecord {
  char pad00[0x2f];
  char flag;                /* 0x2f */
  char pad30[6];
  short x;                  /* 0x36 */
  short y;                  /* 0x38 */
} FlagRecord;

extern ValueHost * DAT_003e48b4;
extern int * FUN_00157d48();
extern FlagRecord * FUN_0019f8d4();
extern int FUN_0019f9ac();
extern int FUN_0023a6f8();

/* Returns 1 when the first lookup value is at least 2, the second is 0, and every flagged record passes the
   FUN_0023a6f8 check on its two shorts; otherwise 0. */
u32 FUN_001d7160(void)
{
  bool ok;
  int *value;
  int count;
  int check;
  u32 result;
  int i;
  FlagRecord *rec;
  
  result = 0;
  ok = false;
  if ((DAT_003e48b4 != 0) &&
     (value = FUN_00157d48(DAT_003e48b4->values,0xbe), *value >= 2)) {
    ok = true;
  }
  if (ok) {
    ok = false;
    if ((DAT_003e48b4 != 0) &&
       (value = FUN_00157d48(DAT_003e48b4->values,0xbf), *value != 0)) {
      ok = true;
    }
    if (!ok) {
      result = 1;
      i = 0;
      count = FUN_0019f9ac();
      if (0 < count) {
        do {
          rec = FUN_0019f8d4(i);
          if (((rec != 0) && (rec->flag != '\0')) &&
             (check = FUN_0023a6f8((int)rec->x,(int)rec->y),
             check == 0)) {
            result = 0;
            break;
          }
          i = i + 1;
          count = FUN_0019f9ac();
        } while (i < count);
      }
    }
  }
  return result;
}
