/* HSTMATCH module=hstp_trans_main.prx start=0x002c6d4c end=0x002c6f80 symbol=FUN_002c6d4c lang=c++ data=0x003ac3dc */
/* Clone of src/eboot/fill_entry_table_002b6fac.cpp (hstclone.py tag s10170158a1r4s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the rows are the shared type, and the walks over them are plain loops; exact match verified; names and types await human review. Data: its string literals (3 strings, 0x003ac3dc-0x003ac41a) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Started from hstgen.py tag v0. */

/* Fills the rows of the judge database, sorts the numbers of the rows that are in use and prints the database. */
#include "hst/judge_entry.h"

extern "C" void FUN_002c6f80(...);
struct Tag {};

struct IntVec { int *data; unsigned size; unsigned cap; int &operator[](unsigned i) { return data[i]; } };
struct Self { void *vptr; EntryVec entries; IntVec ints; };
struct Pair { int key; int idx; }; /* sort key and entry index */

extern "C" {
extern signed char DAT_002dc81c[];
extern int DAT_003ac3d8;
void FUN_002c6ff8(EntryVec *, unsigned, C_002b6eb0 *, Tag);
void FUN_0001cbf0(Pair *, int, int);
void FUN_001b3198(IntVec *, int, int *, Tag);

void FUN_002c6d4c(Self *self)
{
  C_002b6eb0 proto;
  Pair pairs[1024];
  int i;
  int j;
  int k;
  int count;
  Pair *q;

  FUN_002c6ff8(&self->entries, 8, &proto, Tag());
  for (i = 0; i < self->entries.size; i++) {
    C_002b6eb0 *e = &self->entries[i];
    if (i == 0) {
      e->got = 1;
    } else {
      e->got = 0;
    }
    e->no = DAT_002dc81c[i];
    e->id = i;
  }
  pairs[0].key = 0;
  pairs[0].idx = 0;
  q = pairs;
  count = 0;
  for (j = 0; j < self->entries.size; j++, q++) {
    C_002b6eb0 *e = &self->entries[j];
    if (e->got >= 0) {
      count++;
      q->key = e->no;
      q->idx = j;
    } else {
      q->key = 0x7fff;
      q->idx = j;
    }
  }
  FUN_0001cbf0(pairs, 0, self->entries.Size() - 1);
  FUN_001b3198(&self->ints, count, &DAT_003ac3d8, Tag());
  for (k = 0; k < self->ints.size; k++)
    self->ints[k] = self->entries[pairs[k].idx].id;
  FUN_002c6f80("--- JudgeDatabase ---\n");
  for (i = 0; i < self->entries.size; i++) {
    C_002b6eb0 *e = &self->entries[i];
    FUN_002c6f80("ID=%d: Get=%d, No=%d\n", i, e->got, e->no);
  }
  for (i = 0; i < self->ints.size; i++) {
    FUN_002c6f80("No=%d: ID=%d\n", i, self->ints[i]);
  }
}
}
