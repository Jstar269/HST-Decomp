/* HSTMATCH module=EBOOT.BIN start=0x00170068 end=0x00170344 symbol=FUN_00170068 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type selection callbacks, short records and mark arrays; and by an AI agent (Claude Code, claude-opus-5-6): the five indices are plain assignments and the mark is gone; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/flag_tables.h"
#include "hst/chrsel_screen.h"

extern int DAT_0034a77c;
extern void *DAT_0030ebf4;
extern void *DAT_002e05e0;
extern void *DAT_0034179c;
extern int FUN_0024dd40(int, float);
extern int FUN_0024de88(int, int, int);
extern FlagTables *FUN_0016bb88(void);
extern void FUN_00011090(void *, void *, int);
extern void FUN_0017523c(SelectionMenu *, void *);
extern void FUN_0001ca58(void *, void *);
extern void FUN_001b340c(void *, u32);
extern void FUN_0001cb88(void *);
extern void FUN_00171588(SelectionMenu *, int);
extern void FUN_0017c284(u32);

void FUN_00170068(SelectionMenu *self)
{
  u32 key;
  u32 value;
  MenuIndexData *data;
  FlagTables *flags;
  int index;

  key = self->unk558();
  data = self->getIndexData(key);
  index = FUN_0024dd40(DAT_0034a77c, data->unk04);
  if (FUN_0024de88(DAT_0034a77c, 9, index) != 0) {
    self->count = 5;
    self->indices[0] = 0;
    self->indices[1] = 1;
    self->indices[2] = 2;
    self->indices[3] = 3;
    self->indices[4] = 4;
  }
  else {
    self->count = 4;
    self->indices[0] = 0;
    self->indices[1] = 1;
    self->indices[2] = 2;
    self->indices[3] = 0x7fffffff;
    self->indices[4] = 4;
  }
  if (FUN_0024de88(DAT_0034a77c, 0xc, index) != 0) {
    self->unk584 = 3;
  }
  else {
    if (FUN_0024de88(DAT_0034a77c, 7, index) != 0) {
      self->unk584 = 2;
    }
    else {
      if (FUN_0024de88(DAT_0034a77c, 2, index) != 0) {
        self->unk584 = 1;
      }
      else {
        self->unk584 = 0;
      }
    }
  }
  self->unk59c = 1;
  {
    MenuSelection *selection;
    key = self->unk558();
    value = self->unk558();
    value = self->unk550(value);
    selection = self->getSelection(key, value);
    self->current.values = selection->values;
    self->current.unk08 = selection->unk08;
    self->current.unk09 = selection->unk09;
    self->current.unk0a = selection->unk0a;
  }
  self->previous.values = self->current.values;
  self->previous.unk08 = self->current.unk08;
  self->previous.unk09 = self->current.unk09;
  self->previous.unk0a = self->current.unk0a;
  flags = FUN_0016bb88();
  FUN_00011090(self->marks1, flags->marks1, 0x280);
  flags = FUN_0016bb88();
  FUN_00011090(self->marks2, flags->marks2, 0x280);
  flags = FUN_0016bb88();
  FUN_00011090(self->marks3, flags->marks3, 0x280);
  key = self->unk558();
  value = self->unk550(key);
  FUN_0017523c(self, self->getSelection(key, value));
  FUN_0001ca58(&DAT_0030ebf4, &DAT_002e05e0);
  key = self->unk558();
  FUN_001b340c(&DAT_0034179c, key);
  FUN_0001cb88(&DAT_0030ebf4);
  FUN_00171588(self, 0);
  FUN_0017c284(self->unk178);
}
