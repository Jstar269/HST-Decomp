/* HSTMATCH module=hstp_trans_main.prx start=0x001bfd3c end=0x001bfe84 symbol=FUN_001bfd3c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_table.h"
#include "hst/sound_entry.h"

extern SoundEntry DAT_0038d918[];
extern char DAT_00390e3c[];
extern char DAT_00391284[];
extern char DAT_00390e78[];
extern void FUN_001bd5cc(const char *, const char *, const char *, int);
extern int FUN_00014a40(const char *);
extern void FUN_00063778(void *, int, int);
extern int FUN_00063a28(void *, const char *, int);
extern void FUN_001c02ac(SlotTable **, int *, int, int, int);

static inline int play_entry(SlotTable **ref, int idx)
{
  SoundEntry *entry;
  SlotTable *table = *ref;
  int slot_id;
  int valid;

  if (idx < 0 || idx >= 117) {
    FUN_001bd5cc(DAT_00390e3c, DAT_00391284, DAT_00390e78, 3160);
    for (;;) {
    }
  }
  entry = &DAT_0038d918[idx];
  slot_id = entry->slot_id;
  if (idx >= 29 && idx < 117) {
    slot_id += table->court_sound;
  }
  valid = slot_id < SLOT_COUNT;
  if (valid) {
    valid = table->slot[slot_id] != 0;
  }
  if (!valid) {
    return -1;
  }
  if (FUN_00014a40(entry->name) == 0) {
    FUN_00063778(table->slot[slot_id], 0, 0);
  }
  return FUN_00063a28(table->slot[slot_id], entry->name, 0);
}

int FUN_001bfd3c(SlotTable **ref, int idx, int arg2, int arg3)
{
  int handle = play_entry(ref, idx);
  if (handle >= 0) {
    FUN_001c02ac(ref, &handle, arg2, arg3, 0);
  }
  return handle;
}
