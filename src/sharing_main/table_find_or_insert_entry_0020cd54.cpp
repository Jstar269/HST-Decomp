/* HSTMATCH module=hstp_trans_main.prx start=0x0020cd54 end=0x0020cf88 symbol=table_find_or_insert_entry_0020cd54 lang=c++ */
/* Clone of src/eboot/table_find_or_insert_entry_001fe584.cpp (hstclone.py tag s10172123g8r1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the entry type and its constants are those of slot_mgr.h; the entry is copied as a whole, by the copy operations of slot_mgr.h; exact match verified; names and types await human review. */

/* Finds the entry with the id or takes the first free one, sets its fields, and moves it to index 0 unless noMove. */
#include "hst/slot_mgr.h"

extern "C" int table_find_or_insert_entry_0020cd54(ValueEntry *tbl, int id, unsigned char b4, const int *vals, int noMove)
{
  int result = VALUE_UNSET;
  bool found = false;
  ValueEntry *e;
  int i;
  for (i = 0, e = tbl; i < VALUE_TABLE_SIZE; i++, e++) {
    if (e->id == id) {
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
