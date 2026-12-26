/* HSTMATCH module=hstp_trans_main.prx start=0x001c3418 end=0x001c34e4 symbol=FUN_001c3418 lang=c99 */
/* Reconstruction by an AI agent: port of refresh_slot_001b5764.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/slot_handles.h"

extern int DAT_003eaad8[];
extern float DAT_00391520;
extern const char DAT_00391484[];
extern const char DAT_003914b0[];
extern const char DAT_003914d4[];
extern void FUN_001c00d4(int *, int *, float);
extern int FUN_001c2a08(int *, int, int);
extern void FUN_001c328c(const char *, ...);

/* Re-create slot's handle (releasing the old one first), remember it and clear the slot's flag. */
int FUN_001c3418(SlotHandles *self, int slot, int arg)
{
  int *entry;

  if (!(0 <= slot && slot < 4)) {
    FUN_001c328c(DAT_00391484, DAT_003914b0, DAT_003914d4, 487);
    for (;;) {
    }
  }
  entry = &self->handle[slot];

  if (*entry >= 0)
    FUN_001c00d4(DAT_003eaad8, entry, DAT_00391520);
  *entry = FUN_001c2a08(DAT_003eaad8, slot, arg);
  self->flag[slot] = 0;
  return *entry;
}
