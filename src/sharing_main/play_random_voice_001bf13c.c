/* HSTMATCH module=hstp_trans_main.prx start=0x001bf13c end=0x001bf258 symbol=FUN_001bf13c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_table.h"

typedef struct VoiceEntry {
  int bank;
  u8 count;
  u8 pad5[3];
  const char *names[5];
} VoiceEntry;

extern VoiceEntry DAT_0038f030[];
extern u32 DAT_003eaac8;
extern char DAT_00390e3c[];
extern char DAT_00391030[];
extern char DAT_003912e0[];
extern char DAT_00390e78[];
extern void FUN_001bd5cc(const char *, const char *, const char *, int);
extern int FUN_00063a28(int, const char *, int);

int FUN_001bf13c(SlotTable *table, int idx, int sound_id)
{
  VoiceEntry *entry;
  int bank;
  u32 seed;
  int pick;

  if (idx < 0 || idx >= 4) {
    FUN_001bd5cc(DAT_00390e3c, DAT_00391030, DAT_00390e78, 3361);
    for (;;) {
    }
  }
  if (sound_id < 0 || sound_id >= 208) {
    FUN_001bd5cc(DAT_00390e3c, DAT_003912e0, DAT_00390e78, 3362);
    for (;;) {
    }
  }
  entry = &DAT_0038f030[sound_id];
  bank = entry->bank;
  seed = DAT_003eaac8 * 214013 + 2531011;
  DAT_003eaac8 = seed;
  pick = (int)((seed >> 16) & 0x7fff) % entry->count;
  if (bank == 347) {
    if (table->unk778[idx] != 0) {
      return FUN_00063a28(table->unk778[idx], entry->names[pick], 0);
    }
  }
  return -1;
}
