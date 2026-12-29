/* Slot manager: a list of slot entries plus the value tables and flags they are applied with. */
#ifndef HST_SLOT_MGR_H
#define HST_SLOT_MGR_H

#include "hst/mt_chara.h"

#define VALUE_UNSET 0x7fffffff /* marks an unset entry in a value record */

/* State of a slot entry; the step at 0x0017beb4 takes over a requested one. */
typedef enum SlotState { SLOT_STATE_NONE, SLOT_STATE_1, SLOT_STATE_2, SLOT_STATE_3, SLOT_STATE_4, SLOT_STATE_5 } SlotState;

/* Model object a slot entry points at. */
typedef struct SlotObj {
  char pad00[0x108];
  float time;          /* 0x108 playing time of its motion */
  char pad10c[0x1b4 - 0x10c];
  MtChara id;          /* 0x1b4 */
} SlotObj;

typedef struct SlotEntry {
  SlotState state;     /* 0x00 */
  SlotState unk4;      /* 0x04 the requested state, 0 when there is none */
  char pad08[8];
  int sub[0x14];       /* 0x10 sub-object with virtual show/hide slots */
  SlotObj *obj;        /* 0x60 */
  char pad64[4];
  SlotObj *body;       /* 0x68 the model object that carries the motion */
  char pad6c[8];
  SlotObj *unk74;      /* 0x74 a second one that moves with it */
  char pad78[0x85 - 0x78];
  unsigned char unk85; /* 0x85 set by FUN_00092630 (0x75 of sub) */
#ifdef __cplusplus
  void TakeRequest()
  {
    state = unk4;
    unk4 = SLOT_STATE_NONE;
  }
#endif
} SlotEntry;

/* Settings record returned by the settings accessor: the limits SlotMgr.value is clamped to and a position vector. */
typedef struct SlotSettings {
  float unk00;         /* 0x00 */
  char pad04[0x18];
  float lo;            /* 0x1c lower limit of SlotMgr.value */
  float hi;            /* 0x20 upper limit */
  float pos[3];        /* 0x24 position (x, y, z) */
} SlotSettings;

/* The six values of a value record. */
typedef struct ValueSet {
  int v[6];            /* VALUE_UNSET when not set */
} ValueSet;

/* Entry of a value table (FUN_001fe244 and FUN_001fe584 find or insert one). */
typedef struct ValueEntry {
  int id;              /* 0x00 VALUE_UNSET when the entry is free */
  unsigned char b4;
  unsigned char b5;
  unsigned char b6;
  unsigned char b7;
  ValueSet vals;       /* 0x08 */
#ifdef __cplusplus
  ValueEntry() {}
  ValueEntry(const ValueEntry &o) : id(o.id), b4(o.b4), b5(o.b5), b6(o.b6), b7(o.b7), vals(o.vals) {}
  ValueEntry &operator=(const ValueEntry &o)
  {
    id = o.id;
    b4 = o.b4;
    b5 = o.b5;
    b6 = o.b6;
    b7 = o.b7;
    vals = o.vals;
    return *this;
  }
#endif
} ValueEntry;          /* size 0x20 */

#define VALUE_TABLE_SIZE 10 /* entries per value table */

typedef struct SlotMgr {
  char pad00[4];
  int cur;             /* 0x04 index of the current entry */
  SlotEntry **entries; /* 0x08 */
  char pad0c[8];
  int **items;         /* 0x14 */
  unsigned count;      /* 0x18 number of items */
  char pad1c[0x34 - 0x1c];
  float unk34;         /* 0x34 */
  char pad38[0x41 - 0x38];
  unsigned char unk41; /* 0x41 */
  char pad42[2];
  int unk44;           /* 0x44 */
  char pad48[4];
  float value;         /* 0x4c clamped by the limits of the settings record */
  int unk50;           /* 0x50 */
  int unk54;           /* 0x54 */
  char pad58[4];
  ValueEntry table[VALUE_TABLE_SIZE]; /* 0x5c */
  int unk19c;          /* 0x19c */
  ValueEntry table1a0[VALUE_TABLE_SIZE]; /* 0x1a0 */
  int unk2e0;          /* 0x2e0 */
  char sub2e4[4];      /* 0x2e4 */
} SlotMgr;

#endif
