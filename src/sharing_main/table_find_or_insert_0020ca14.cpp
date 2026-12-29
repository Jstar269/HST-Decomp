/* HSTMATCH module=hstp_trans_main.prx start=0x0020ca14 end=0x0020cd54 symbol=FUN_0020ca14 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/table_find_or_insert_001fe244.cpp, its twin: addresses substituted by try/twins-20261026/port.py; no other change); corrected by an AI agent (Claude Code, claude-opus-5-6): the entry type and its constants are those of slot_mgr.h; the entry is copied as a whole, by the copy operations of slot_mgr.h; exact match verified; names and types await human review. */

/* Find-or-insert in a table of 10 32-byte entries (id, four byte fields, six int values at +8): looks for an entry with
   the same id and tag byte (b7); a hit at index 0 waits on FUN_00048e38 (or sets DAT_003f3478 when `noMove`), sets the
   out flag and refreshes id/b4/b5 and every value that is not the 0x7fffffff "unset" marker; otherwise the first free
   entry (id == 0x7fffffff) is filled. A new or refreshed entry with index != 0 is moved to the front (unless `noMove`)
   by shifting the entries above it down; returns the index (0 after a move) or 0x7fffffff when nothing was found or
   free. Caller: FUN_00189c90. Names provisional. */
#include "hst/slot_mgr.h"

extern "C" {
extern unsigned char DAT_003f3478;
int FUN_00048e38(int);
void FUN_002c76f8(int);
}

extern "C" int FUN_0020ca14(ValueEntry *tbl, unsigned char *outFlag, int id, unsigned char b4, const int *vals,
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
          while (!FUN_00048e38(1)) {
            FUN_002c76f8(100000);
            n++;
            if (n > 100) break;
          }
        } else {
          DAT_003f3478 = 1;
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
