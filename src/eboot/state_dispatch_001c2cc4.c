/* HSTMATCH module=EBOOT.BIN start=0x001c2cc4 end=0x001c2e3c symbol=FUN_001c2cc4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a7/v21), corrected by an AI agent (Codex, gpt-6.3-astra): typed the dispatch state, threshold and both item outputs; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct DispatchItem {
  char pad00[0x134];
  u8 unk134;
} DispatchItem;

typedef struct DispatchState {
  char pad00[8];
  int step;
  char pad0c[0x18 - 0xc];
  u32 unk18;
  char pad1c[0x90 - 0x1c];
  u8 unk90;
  u8 unk91;
  char pad92[2];
  int threshold;
  char unk98[0x10];
  DispatchItem *first;
  DispatchItem *second;
} DispatchState;

extern u32 DAT_00341d84;
extern u32 DAT_0034a2e0;
extern void FUN_001c38c0();
extern int FUN_001c38e0(DispatchState *, char *, DispatchItem **, DispatchItem **);
extern void FUN_001c9750();
extern void FUN_001cd88c();
extern void FUN_001fcfc0();
extern void FUN_001fd0e4();
extern u32 FUN_001fd154();
extern void FUN_00225d54();
extern void FUN_00225d98();

void FUN_001c2cc4(DispatchState *self)
{
  bool handled;
  int state;
  DispatchItem *second;
  u32 value;

  if (self->step == 0) {
    FUN_00225d54(DAT_0034a2e0,0,0);
    FUN_00225d98(DAT_0034a2e0);
  }
  if (self->step >= self->threshold) {
    if ((self->threshold == self->step) &&
       FUN_001c38e0(self, self->unk98, &self->first, &self->second) != 0) {
      if (self->first != 0) {
        self->first->unk134 = 0;
      }
      second = self->second;
      if (second != 0) {
        second->unk134 = 0;
      }
      value = self->unk18;
      FUN_001fcfc0(value,self->unk98,self->first,
                   self->second);
    }
    handled = false;
    state = FUN_001fd154();
    switch (state) {
    case 1:
      self->unk90 = 1;
      self->unk91 = 1;
      handled = true;
      break;
    case 2:
      self->unk90 = 1;
      self->unk91 = 0;
      handled = true;
      break;
    case 3:
      self->unk90 = 0;
      handled = true;
      break;
    }
    if (handled) {
      FUN_001fd0e4();
      FUN_001cd88c(self,0,1);
      if (self->first != 0) {
        self->first->unk134 = 1;
      }
      second = self->second;
      if (second != 0) {
        second->unk134 = 1;
      }
      FUN_001c38c0(self,0);
      FUN_001c9750(self->unk18);
      DAT_00341d84 = 0;
    }
  }
  return;
}
