/* Player objects of the 0x96000 sources: the player list, a player's slot index and flag, and the per-slot record copied out of a row. */
#ifndef HST_PLAYER_RECORD_H
#define HST_PLAYER_RECORD_H

#include "hst/types.h"
#include "hst/player_slot.h"

#define PLAYER_SLOTS 4   /* entries of the player list */

typedef struct PlayerStatus {
    char pad00[0x1d4];
    int unk1d4;
} PlayerStatus;

typedef struct ModelTrack {
  int id;
  char pad04[4];
  u8 flag;
  char pad09[0x14 - 9];
  float time;
  char pad18[0x34 - 0x18];
} ModelTrack;

typedef struct ModelTracks {
  char pad00[0xf0];
  ModelTrack tracks[3];
} ModelTracks;

typedef struct SlotModel {
  char pad00[0x58];
  ModelTracks *effect;
} SlotModel;

typedef struct SlotPlayer {
  char pad0[0x144];
  u32 unk144;
  int index;           /* 0x148 slot index of the player */
  char pad14c[0x168 - 0x14c];
  int unk168;
  char pad16c[0x1b4 - 0x16c];
  u8 unk1b4;           /* 0x1b4 */
  char pad1b5[0x41c - 0x1b5];
  int unk41c;
  char pad420[0x550 - 0x420];
  Mat4 matrix;         /* 0x550 */
  char pad590[0x10];
  Float4 scale;        /* 0x5a0 */
  u8 unk5b0[2];
  char pad5b2[2];
  int unk5b4;
  u8 unk5b8;
  char unk5b9;
  char pad5ba[2];
  SlotModel *model;    /* 0x5bc */
  char pad5c0[0x10];
  char effect[8];      /* 0x5d0 */
} SlotPlayer;

typedef struct PlayerTotals {
    char pad00[0x1ec];
    int unk1ec;
    char pad1f0[0x18];
    int unk208;
} PlayerTotals;

typedef struct PlayerList {
  char pad0[0x70];
  SlotPlayer *players[PLAYER_SLOTS]; /* 0x70 */
  char pad80[8];
  PlayerStatus *status; /* 0x88 */
  char pad8c[0x14];
  PlayerTotals *totals; /* 0xa0 */
} PlayerList;

/* Record stored in a slot row (also mirrored into globals). */
typedef struct SlotRecord {
  Float4 a;            /* 0x00 */
  Float4 b;            /* 0x10 */
  float c0, c1, c2, c3; /* 0x20 */
  int d0;              /* 0x30 */
  short d1;            /* 0x34 */
  signed char d2;      /* 0x36 */
  signed char d3;      /* 0x37 */
  int d4;              /* 0x38 */
} SlotRecord;

typedef struct SlotWorld {
    char pad00[0x780];
    int unk780;
} SlotWorld;

typedef struct SlotMotion {
  short id;
  signed char flag;
  char pad03;
  float time;
  int unk08;
} SlotMotion;

/* Row returned by the slot table lookup. */
typedef struct SlotRow {
  char pad00[0xc];
  char counters[17][PLAYER_SLOTS]; /* 0x0c */
  SlotMotion motion[2]; /* 0x50 */
  char pad68[0xf0 - 0x68];
  SlotRecord rec;      /* 0xf0 */
} SlotRow;

#endif
