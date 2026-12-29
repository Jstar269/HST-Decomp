/* HSTMATCH module=hstp_trans_main.prx start=0x001d1050 end=0x001d11c8 symbol=FUN_001d1050 lang=c99 */
/* Clone of src/eboot/state_dispatch_001c2cc4.c (hstclone.py tag dsn45), from Ghidra pseudocode (hstgen.py tag a7/v21), corrected by an AI agent (Codex, gpt-6.3-astra): typed the dispatch state, threshold and both item outputs; exact match verified; names and types await human review. */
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

extern u32 DAT_003eb0bc;
extern u32 DAT_003f3610;
extern void FUN_001d1c4c();
extern int FUN_001d1c6c(DispatchState *, char *, DispatchItem **, DispatchItem **);
extern void FUN_001d7be4();
extern void FUN_001dbf68();
extern void FUN_0020b738();
extern void FUN_0020b8b4();
extern u32 FUN_0020b924();
extern void FUN_002352c8();
extern void FUN_0023530c();

void FUN_001d1050(DispatchState *self)
{
  bool handled;
  int state;
  DispatchItem *second;
  u32 value;

  if (self->step == 0) {
    FUN_002352c8(DAT_003f3610,0,0);
    FUN_0023530c(DAT_003f3610);
  }
  if (self->step >= self->threshold) {
    if ((self->threshold == self->step) &&
       FUN_001d1c6c(self, self->unk98, &self->first, &self->second) != 0) {
      if (self->first != 0) {
        self->first->unk134 = 0;
      }
      second = self->second;
      if (second != 0) {
        second->unk134 = 0;
      }
      value = self->unk18;
      FUN_0020b738(value,self->unk98,self->first,
                   self->second);
    }
    handled = false;
    state = FUN_0020b924();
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
      FUN_0020b8b4();
      FUN_001dbf68(self,0,1);
      if (self->first != 0) {
        self->first->unk134 = 1;
      }
      second = self->second;
      if (second != 0) {
        second->unk134 = 1;
      }
      FUN_001d1c4c(self,0);
      FUN_001d7be4(self->unk18);
      DAT_003eb0bc = 0;
    }
  }
  return;
}
