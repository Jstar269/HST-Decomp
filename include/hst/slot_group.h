/* Layout of the four-slot actor group object and the UI host it reports to. */
#ifndef HST_SLOT_GROUP_H
#define HST_SLOT_GROUP_H

#define SLOT_GROUP_COUNT 4

typedef struct SlotVector {
    float x, y, z, w;
#ifdef __cplusplus
    SlotVector() {}
#endif
} SlotVector;

typedef struct SlotMatrix {
    SlotVector r0, r1, r2, r3;
} SlotMatrix;

typedef struct SlotNode {
    char pad[0x50];
    SlotVector pos;
} SlotNode;

typedef struct GroupSlot {
#ifdef __cplusplus
    virtual void m0();
    virtual void m1();
    virtual void m2(int);
    char pad04[0x58 - 4];
#else
    char pad[0x58];
#endif
    SlotNode *attached; /* 0x58 */
} GroupSlot;

typedef struct GroupChild {
#ifdef __cplusplus
    virtual ~GroupChild();
    char pad04[0x90 - 4];
#else
    char pad[0x90];
#endif
    void *table; /* 0x90 */
    int kind; /* 0x94 */
    char pad98[0x110 - 0x98];
    float unk110; /* 0x110 */
} GroupChild;

typedef struct SlotGroup {
    char *sceneFuncs;
    char pad04[0x3c - 4];
    char *stateFuncs; /* 0x3c */
    char pad40[0x3a0 - 0x40];
    GroupSlot *slot[SLOT_GROUP_COUNT]; /* 0x3a0 */
    int param[SLOT_GROUP_COUNT]; /* 0x3b0 */
    char pad3c0[0x3cc - 0x3c0];
    int selected; /* 0x3cc */
    char pad3d0[0x410 - 0x3d0];
    SlotMatrix mat[SLOT_GROUP_COUNT]; /* 0x410 */
    char pad510[4];
    unsigned char active; /* 0x514 */
    char pad515[0x521 - 0x515];
    unsigned char flag; /* 0x521 */
    char pad522[0x524 - 0x522];
    unsigned int mode; /* 0x524 */
    char pad528[0x560 - 0x528];
    void *ring; /* 0x560 */
    void *unk564;
    char pad568[0x584 - 0x568];
    GroupChild *child; /* 0x584 */
    char pad588[0x5b4 - 0x588];
    int handle; /* 0x5b4 */
} SlotGroup;

typedef struct HostSub {
    char pad[0x3c];
    char widget[1]; /* 0x3c */
} HostSub;

typedef struct UiHost {
    char pad[0xa8];
    HostSub *sub; /* 0xa8 */
} UiHost;

#endif
