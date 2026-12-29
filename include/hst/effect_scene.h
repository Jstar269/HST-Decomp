/* Effect scene object (vtable with a deleting destructor): owned member objects, slot arrays and variable blocks. */
#ifndef HST_EFFECT_SCENE_H
#define HST_EFFECT_SCENE_H

#include "hst/types.h"

/* Number of entries in each of the two slot arrays. */
#define EFFECT_SLOT_COUNT 10

#ifdef __cplusplus
/* An effect owned by the scene, deleted through its virtual destructor. */
struct OwnedEffect {
    virtual ~OwnedEffect();
};

/* Effect whose state is reset on teardown; only one word is known. */
struct EffectSel : OwnedEffect {
    virtual ~EffectSel();
    char pad04[0xd0 - 4];
    int unkd0;                               /* 0xd0 */
};

/* Growable array of owned effects: data, count, capacity. Its destructor is a function of the game, one for each module. */
struct EffectObjVecBase {
    OwnedEffect **data;                      /* 0x00 */
    unsigned size;                           /* 0x04 */
    unsigned capacity;                       /* 0x08 */
    ~EffectObjVecBase();
};
/* The allocator the container hands to its helpers. */
struct EffectAlloc {};
struct EffectObjVec : EffectObjVecBase {
    OwnedEffect *&operator[](unsigned i) { return data[i]; }
    void clear() { shrink(size, EffectAlloc()); }
    void shrink(int n, EffectAlloc) { size -= n; }
};

/* Map of the scene. The library wraps its tree in further classes with implicit destructors; the names are provisional. */
struct EffectTree {
    char unk00[0x10];
    ~EffectTree();
};
struct EffectTreeImp : EffectTree {};
struct EffectTreeDeleter : EffectTreeImp {};
struct EffectMap : EffectTreeDeleter {};
#else
typedef struct OwnedEffect OwnedEffect;
typedef struct EffectSel EffectSel;
typedef struct EffectObjVec {
    OwnedEffect **data;                      /* 0x00 */
    unsigned size;                           /* 0x04 */
    unsigned capacity;                       /* 0x08 */
} EffectObjVec;
typedef struct EffectMap {
    char unk00[0x10];
} EffectMap;
#endif

typedef struct EffectScene {
    const void *vtable;                      /* 0x00 */
    char pad04[0x38];
    void *member3c;                          /* 0x3c owned member, created on demand */
    void *member40;                          /* 0x40 */
    void *member44;                          /* 0x44 */
    void *member48;                          /* 0x48 */
    void *member4c;                          /* 0x4c */
    void *member50;                          /* 0x50 */
    void *member54;                          /* 0x54 */
    void *member58;                          /* 0x58 */
    void *unk5c;                             /* 0x5c released with its own destructor */
    char pad60[0x10];
    void *unk70;                             /* 0x70 released with its own destructor */
    OwnedEffect *unk74;                      /* 0x74 */
    OwnedEffect *unk78;                      /* 0x78 */
    char pad7c[0xe8];
    OwnedEffect *slotsA[EFFECT_SLOT_COUNT];  /* 0x164 */
    OwnedEffect *slotsB[EFFECT_SLOT_COUNT];  /* 0x18c */
    EffectObjVec objs;                       /* 0x1b4 */
    EffectSel *sel;                          /* 0x1c0 effect whose state is reset on teardown */
    u8 unk1c4;                               /* 0x1c4 */
    char pad1c5[3];
    int unk1c8;                              /* 0x1c8, -1 when unset */
    char pad1cc[4];
    void *table1d0;                          /* 0x1d0 array of four 0x1b0-byte objects, created on demand */
    void *block1d4;                          /* 0x1d4 four-byte block, created on demand */
    void *unk1d8;                            /* 0x1d8 released with its own destructor */
    void *unk1dc;                            /* 0x1dc released with its own destructor */
    char arr1e0[0x40];                       /* 0x1e0 four elements of 0x10 bytes */
    char arr220[0xc0];                       /* 0x220 sixteen elements of 0xc bytes */
    EffectMap map;                           /* 0x2e0 */
} EffectScene;

#endif
