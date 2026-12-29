/* HSTMATCH module=hstp_trans_main.prx start=0x0017c2b4 end=0x0017c590 symbol=FUN_0017c2b4 lang=c99 */
/* Reconstruction by an AI agent: clone of the source of menu_init_00170068.c in the other module, addresses substituted by a script (try/ow1104b/twinclone.py); corrected by an AI agent (Codex, gpt-6.3-astra): type selection callbacks, short records and mark arrays; and by an AI agent (Claude Code, claude-opus-5-6): the five indices are plain assignments and the mark is gone; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/flag_tables.h"
#include "hst/chrsel_screen.h"

extern int DAT_003f3aac;
extern void *DAT_003b7ebc;
extern void *DAT_00387be8;
extern void *DAT_003eaad8;
extern int FUN_0025df78(int, float);
extern int FUN_0025e0c0(int, int, int);
extern FlagTables *FUN_00177d4c(void);
extern void FUN_00011090(void *, void *, int);
extern void FUN_00181680(SelectionMenu *, void *);
extern void FUN_0001c5f4(void *, void *);
extern void FUN_001c17bc(void *, u32);
extern void FUN_0001c73c(void *);
extern void FUN_0017d8b4(SelectionMenu *, int);
extern void FUN_00188978(u32);

void FUN_0017c2b4(SelectionMenu *self)
{
  u32 key;
  u32 value;
  MenuIndexData *data;
  FlagTables *flags;
  int index;

  key = self->unk558();
  data = self->getIndexData(key);
  index = FUN_0025df78(DAT_003f3aac, data->unk04);
  if (FUN_0025e0c0(DAT_003f3aac, 9, index) != 0) {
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
  if (FUN_0025e0c0(DAT_003f3aac, 0xc, index) != 0) {
    self->unk584 = 3;
  }
  else {
    if (FUN_0025e0c0(DAT_003f3aac, 7, index) != 0) {
      self->unk584 = 2;
    }
    else {
      if (FUN_0025e0c0(DAT_003f3aac, 2, index) != 0) {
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
  flags = FUN_00177d4c();
  FUN_00011090(self->marks1, flags->marks1, 0x280);
  flags = FUN_00177d4c();
  FUN_00011090(self->marks2, flags->marks2, 0x280);
  flags = FUN_00177d4c();
  FUN_00011090(self->marks3, flags->marks3, 0x280);
  key = self->unk558();
  value = self->unk550(key);
  FUN_00181680(self, self->getSelection(key, value));
  FUN_0001c5f4(&DAT_003b7ebc, &DAT_00387be8);
  key = self->unk558();
  FUN_001c17bc(&DAT_003eaad8, key);
  FUN_0001c73c(&DAT_003b7ebc);
  FUN_0017d8b4(self, 0);
  FUN_00188978(self->unk178);
}
