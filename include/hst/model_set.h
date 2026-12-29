/* Set of up to six model objects owned by one scene entity (the 0x93000 sources) and the model object view they use. */
#ifndef HST_MODEL_SET_H
#define HST_MODEL_SET_H

#include "hst/vec.h"

#include "hst/types.h"
#include "hst/blob_shadow.h"

#define MODEL_SLOT_COUNT 6 /* model[] length; DAT_002beb1c lists the slots in update order */
#define MODEL_SLOT_MAIN 2  /* slot most helpers forward to */

/* One model object. */
typedef struct ModelObj {
  char pad00[0x30];
  char unk30[0x30];   /* 0x30 sub-record passed by address */
  float unk60[4];     /* 0x60 vector returned by the fallback getter */
  char pad70[0x54];
  float unkc4;        /* 0xc4 */
  char padc8[8];
  float unkd0;        /* 0xd0 */
  char padd4[0xac];
  int unk180;         /* 0x180 */
  char pad184[0x2c];
  int unk1b0;         /* 0x1b0 state id (5 and 2 are tested by the update) */
} ModelObj;

#define MSET_ENTRY_COUNT 7 /* entries in the heap table at +0x24 */

#define MSET_LINK_COUNT 7  /* ids at +0x04, reset to -1 */

/* Owner of the model slots. */
typedef struct ModelSet {
  void *vtbl;                      /* 0x00 */
  int link[MSET_LINK_COUNT];       /* 0x04 ids, -1 when unset */
  int unk20;                       /* 0x20 index; negative when unset */
  BlobShadow *entries;             /* 0x24 heap table of MSET_ENTRY_COUNT shadows, one for each bone, 0 when not built */
  int level;                       /* 0x28 clamped mode value, negative disables the table fill */
  char pad2c[4];
  float vecA[4];                   /* 0x30 reset to -1 in each lane */
  float vecB[4];                   /* 0x40 reset to (0, 1, 0, 0) */
  ModelObj *model[MODEL_SLOT_COUNT]; /* 0x50 cleared by the reset */
  int unk68;                       /* 0x68 -1 when unset */
  int unk6c;                       /* 0x6c */
  int unk70;                       /* 0x70 */
  s8 unk74;                        /* 0x74 */
  u8 unk75;                        /* 0x75 */
  char pad76[10];
  char unk80[0x30];                /* 0x80 float4 area, passed by address */
  char unkb0[0x30];                /* 0xb0 float4 area, passed by address */
} ModelSet;

#endif
