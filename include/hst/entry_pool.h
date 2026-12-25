/* Pool of 0x40-byte entries searched by key, and the object that owns it (constructor, deleting destructor, key lookup). */
#ifndef HST_ENTRY_POOL_H
#define HST_ENTRY_POOL_H

#include "hst/types.h"

#define ENTRY_POOL_SLOTS 0x80   /* entries in the pool */

typedef struct PoolEntry {
    float yaw_deg;       /* 0x00 */
    float distance;      /* 0x04 */
    float fov;           /* 0x08 */
    float height;        /* 0x0c */
    int point_kind;      /* 0x10 which point the camera is placed around */
    float target_height; /* 0x14 */
    float shift_x;       /* 0x18 added to camera and target */
    float shift_z;       /* 0x1c */
    int unk20;
    int unk24;
    int unk28;
    float unk2c;
    int key;          /* 0x30, compared by the lookup */
    int unk34;        /* 0x34, cleared on creation */
    u32 unk38;        /* 0x38, cleared on creation */
    u32 unk3c;        /* 0x3c, set to 1 on creation */
} PoolEntry;

typedef struct EntryPoolObj {
    const void *vtable;       /* 0x00 */
    char pad04[0x3c - 4];
    void *sub;                /* 0x3c, owned object, deleted through its vtable */
    u32 unk40;                /* 0x40 */
    u32 unk44;                /* 0x44 */
} EntryPoolObj;

#endif
