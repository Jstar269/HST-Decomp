/* Global game record, as far as the challenge lobby uses it: per-slot flag bytes and the word after them. */
#ifndef HST_GAME_RECORD_H
#define HST_GAME_RECORD_H

#include "hst/types.h"
#include "hst/side_table.h"

#define RECORD_SLOT_COUNT 10   /* challenge slots whose flag byte is kept */
#define SLOT_FLAG_BIT7 0x80    /* set by the lobby in states 6 and 7, tested by the slot refresh */

/* Part of the record that holds the slot flags; reached through its own base to keep offsets small. */
typedef struct RecordSlots {
  int intVars[256];                /* 0x000 */
  float floatVars[256];            /* 0x400 */
  SideRow rows[1025];             /* 0x0800, row 1024 is valid */
  char pad5814[0x8800 - 0x5814];
  u8 unk8800[1024];               /* 0x8800 */
  u8 unk8c00[256];                /* 0x8c00 */
  u8 slot_flags[16];              /* 0x8d00, ten challenge slots and six more flag bytes */
  s8 lobbyItemStat[RECORD_SLOT_COUNT][6][16];       /* 0x8d10 */
  s8 lobbyGimmickStat[RECORD_SLOT_COUNT][6][8][8]; /* 0x90d0 */
  char pad9fd0[0xab24 - 0x9fd0];
  int unkab24;                      /* 0xab24 */
} RecordSlots;

typedef struct GameRecord {
  char pad0[0x3500];
  RecordSlots slots;                /* 0x3500 */
} GameRecord;

/* The slot part of the record. */
static inline RecordSlots *GetSlots(GameRecord *record)
{
  return &record->slots;
}

#endif
