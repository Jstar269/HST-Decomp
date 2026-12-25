/* Object driven by the timed-blend sources: elapsed/duration timer, two mode override slots and a node reference. */
#ifndef HST_BLEND_OBJ_H
#define HST_BLEND_OBJ_H

#define BLEND_MODE_NONE (-1) /* override slot unset */

struct BlendNode;
struct PoolEntry;
struct PrizeCamera;

typedef struct BlendObj {
  char pad0[0x3c];
  struct PrizeCamera *cams[3]; /* 0x3c cameras: the shown one and the two that it blends between */
  struct PoolEntry *keys[3];   /* 0x48 entry that each camera was set from */
  int tableIndex;          /* 0x54 index into a 64-byte-entry table */
  int unk58;               /* 0x58 */
  char pad5c[0x68 - 0x5c];
  int pointIndex;          /* 0x68 index handed to the point lookup */
  float elapsed;           /* 0x6c */
  float duration;          /* 0x70 */
  int unk74;               /* 0x74 */
  int overrideA;           /* 0x78 BLEND_MODE_NONE when unset */
  int overrideB;           /* 0x7c */
  char pad80[0x10];
  struct BlendNode **nodeRef; /* 0x90 */
  int unk94;               /* 0x94 */
} BlendObj;

#endif
