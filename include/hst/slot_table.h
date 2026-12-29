/* Slot table object used by the 0x1af000-0x1b0000 sources (slot reset, BGM start). */
#ifndef HST_SLOT_TABLE_H
#define HST_SLOT_TABLE_H

#include "hst/types.h"

#define SLOT_COUNT 0x1da /* number of slot pointers; also the "no slot" index */
#define SLOT_KEEP 0x58   /* slot that the reset leaves alone */

#ifdef __cplusplus
/* Object owned by a slot; the table keeps it as an untyped pointer. */
struct SlotObject {
  ~SlotObject();
};
#endif

typedef struct SlotTable {
  void *slot[SLOT_COUNT]; /* 0x000 owned objects; deleted and cleared by the reset */
  int unk768[4];          /* 0x768 */
  int unk778[4];          /* 0x778 */
  int unk788;             /* 0x788 */
  int unk78c[2];          /* 0x78c */
  int unk794;             /* 0x794 */
  u8 unk798[4];           /* 0x798 */
  int court_sound;        /* 0x79c current court sound index, -1 when none */
  int unk7a0;             /* 0x7a0 */
  int unk7a4;             /* 0x7a4 */
  int unk7a8;             /* 0x7a8 */
  int unk7ac;             /* 0x7ac */
  int unk7b0;             /* 0x7b0 */
  int unk7b4;             /* 0x7b4 */
  int unk7b8;             /* 0x7b8 */
  int unk7bc;             /* 0x7bc */
  int unk7c0;             /* 0x7c0 */
  int unk7c4;             /* 0x7c4 */
  int unk7c8;             /* 0x7c8 */
  int cur;                /* 0x7cc current state id, SLOT_COUNT when none */
  char pad7d0[8];
  int unk7d8;             /* 0x7d8 */
  u8 unk7dc;              /* 0x7dc */
} SlotTable;

#ifdef __cplusplus
/* Deletes the object of a slot and marks the slot as empty. */
static inline void ReleaseSlot(SlotTable *table, int slot) {
  if (table->slot[slot] != 0) {
    delete (SlotObject *)table->slot[slot];
    table->slot[slot] = 0;
  }
}
#endif

#endif
