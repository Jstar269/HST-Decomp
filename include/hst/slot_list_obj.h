/* Transition between two screens: how long it takes, the picture of the mask, its state and a table of seven owned
   slots. */
#ifndef HST_SLOT_LIST_OBJ_H
#define HST_SLOT_LIST_OBJ_H

#include "hst/types.h"

#define SLOT_LIST_COUNT 7 /* length of the owned slot table */

struct Sheet;

typedef struct SlotListObj {
  u32 vtable;                      /* 0x00 */
  float duration;                  /* 0x04 frames of one half of the transition, 30 after a reset */
  float unk08;                     /* 0x08 30 after a reset */
  void *ownedA;                    /* 0x0c owned sub-object, deleted by the destructor */
  void *ownedB;                    /* 0x10 owned sub-object, freed by a helper */
  struct Sheet *mask;              /* 0x14 picture of the mask */
  void *slots[SLOT_LIST_COUNT];    /* 0x18 owned slot objects */
  char pad34[4];
  float unk38;                     /* 0x38 frame of the transition */
  float step;                      /* 0x3c frames for each update */
  u8 unk40;                        /* 0x40 the old screen is still shown */
  u8 grabbed;                      /* 0x41 the old screen has been captured */
  char pad42[2];
  int direction;                   /* 0x44 how the mask is mirrored */
  int kind;                        /* 0x48 */
  u8 unk4c;                        /* 0x4c */
  u8 unk4d;                        /* 0x4d */
  u8 unk4e;                        /* 0x4e */
  char pad4f;
  u32 unk50;                       /* 0x50 */
  u8 unk54;                        /* 0x54 */
} SlotListObj;

#endif
