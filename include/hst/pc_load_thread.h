/* Character load thread: the model it fills, the animations it keeps and the character record it reads. Field names are
   a guess from the sources that use them. */
#ifndef HST_PC_LOAD_THREAD_H
#define HST_PC_LOAD_THREAD_H

enum { PC_PARTS = 6, PC_PART_KEEP = 0x7fffffff };

struct Motion { int data; int pad[3]; };

struct FaceAnim;

/* Character model with its loadable parts. */
struct PcModel {
    char pad00[0x50];
    int motionsOn;                      /* 0x50 */
    char pad54[4];
    FaceAnim *anim;                     /* 0x58 */
    char pad5c[8];
    FaceAnim *extraAnim;                /* 0x64 */
    int bodyType;                       /* 0x68 */
};

/* Character record of the tables. */
struct PcRecord {
    short face;                         /* 0x00 */
    char pad02[0xa];
    unsigned char bodyType;             /* 0x0c */
    unsigned char variant;              /* 0x0d */
    char pad0e[0x24 - 0xe];
    unsigned char sex;                  /* 0x24 */
};

struct MotionTag {};

struct MotionList {
    Motion **data;
    unsigned size;
    unsigned cap;
};

struct PcLoadThread {
    PcModel *model;                     /* 0x00 */
    MotionList motions;                 /* 0x04 */
};

#endif
