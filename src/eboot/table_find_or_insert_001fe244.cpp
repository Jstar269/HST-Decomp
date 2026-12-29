/* HSTMATCH module=EBOOT.BIN start=0x001fe244 end=0x001fe584 symbol=FUN_001fe244 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); corrected by an AI agent (Claude Code, claude-opus-5-6): the entry type and its constants are those of slot_mgr.h; the entry is copied as a whole, by the copy operations of slot_mgr.h; exact match verified; names and types await human review. */

/* Find-or-insert in a table of 10 32-byte entries (id, four byte fields, six int values at +8): looks for an entry with
   the same id and tag byte (b7); a hit at index 0 waits on FUN_00049094 (or sets DAT_0034a140 when `noMove`), sets the
   out flag and refreshes id/b4/b5 and every value that is not the 0x7fffffff "unset" marker; otherwise the first free
   entry (id == 0x7fffffff) is filled. A new or refreshed entry with index != 0 is moved to the front (unless `noMove`)
   by shifting the entries above it down; returns the index (0 after a move) or 0x7fffffff when nothing was found or
   free. Caller: FUN_0017d59c. Names provisional. */
#include "hst/slot_mgr.h"

extern "C" {
extern unsigned char DAT_0034a140;
int FUN_00049094(int);
void FUN_002b7958(int);
}

extern "C" int FUN_001fe244(ValueEntry *tbl, unsigned char *outFlag, int id, unsigned char b4, const int *vals,
                            int noMove, unsigned char tag)
{
  int result = VALUE_UNSET;
  bool found = false;
  ValueEntry *e;
  int i;
  for (i = 0, e = tbl; i < VALUE_TABLE_SIZE; i++, e++) {
    if (e->id == id && e->b7 == tag) {
      if (i == 0) {
        if (noMove == 0) {
          int n = 0;
          while (!FUN_00049094(1)) {
            FUN_002b7958(100000);
            n++;
            if (n > 100) break;
          }
        } else {
          DAT_0034a140 = 1;
        }
        if (outFlag != 0) *outFlag = 1;
      }
      e->id = id;
      if (e->b4 == 0) e->b4 = b4;
      e->b5 = 0;
      for (int j = 0; j < 6; j++) {
        if (vals[j] != VALUE_UNSET) e->vals.v[j] = vals[j];
      }
      found = true;
      result = i;
      break;
    }
  }
  if (!found) {
    int j;
    for (j = 0, e = tbl; j < VALUE_TABLE_SIZE; j++, e++) {
      if (e->id == VALUE_UNSET) {
        e->id = id;
        if (e->b4 == 0) e->b4 = b4;
        found = true;
        result = j;
        e->vals.v[0] = vals[0];
        e->vals.v[1] = vals[1];
        e->vals.v[2] = vals[2];
        e->vals.v[3] = vals[3];
        e->vals.v[4] = vals[4];
        e->vals.v[5] = vals[5];
        e->b7 = tag;
        e->b5 = 0;
        break;
      }
    }
  }
  if (found && noMove == 0 && result != 0) {
    ValueEntry *p = tbl + result;
    ValueEntry tmp = *p;
    for (; result > 0; result--) {
      *p = p[-1];
      if (result == 1) p->b5 = 0;
      p--;
    }
    *tbl = tmp;
    result = 0;
  }
  return result;
}
