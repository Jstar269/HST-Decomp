#ifndef HST_FOOTPRINT_MGR_H
#define HST_FOOTPRINT_MGR_H
/* Footprints of the players: one record per player with the two foot bones and the foot that is up. */
#include "hst/char_model.h"

struct FootVec {
    float x, y, z, w;
    FootVec() {}
    FootVec(const FootVec &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct FootMat {
    FootVec r0, r1, r2, r3;
    FootMat() {}
    FootMat(const FootMat &o)
    {
        r0.x = o.r0.x;
        r0.y = o.r0.y;
        r0.z = o.r0.z;
        r0.w = o.r0.w;
        r1.x = o.r1.x;
        r1.y = o.r1.y;
        r1.z = o.r1.z;
        r1.w = o.r1.w;
        r2.x = o.r2.x;
        r2.y = o.r2.y;
        r2.z = o.r2.z;
        r2.w = o.r2.w;
        r3.x = o.r3.x;
        r3.y = o.r3.y;
        r3.z = o.r3.z;
        r3.w = o.r3.w;
    }
} __attribute__((aligned(16)));

struct FootBones {
    int a;
    int b;
    FootBones() : a(-1), b(-1) {}
};

struct FootTimes {
    float unk00;
    float start;
    FootTimes() : unk00(0.0f), start(0.0f) {}
};

struct FootRecord {
    FootBones bones;        /* 0x00 */
    int state;              /* 0x08 0: foot A comes next, 1: foot B, 2: wait for the start time */
    FootTimes times;        /* 0x0c */
    bool large;             /* 0x14 larger, mirrored print */
    FootRecord() : state(2) {}
};

#ifndef FOOT_RECORDS_GROW
#define FOOT_RECORDS_GROW FUN_000ed87c      /* out-of-line grow; the Sharing module names its own copy */
#endif

struct FootGrowTag {};
struct FootRecordVec;
extern "C" void FOOT_RECORDS_GROW(FootRecordVec *, const FootRecord *, FootGrowTag);

struct FootRecordVec {
    FootRecord *data;
    unsigned size;
    unsigned cap;
    FootRecord &operator[](unsigned i) { return data[i]; }
    void push_back(const FootRecord &x, FootGrowTag = FootGrowTag())
    {
        if (size < cap) {
            FootRecord *p = data + size;
            if (p != 0)
                *p = x;
            ++size;
        } else {
            FOOT_RECORDS_GROW(this, &x, FootGrowTag());
        }
    }
};

struct FootSprite;

struct FootprintMgr {
    char pad00[0x40];
    FootSprite *sprites[6]; /* 0x40 the print of each player, then two shared ones */
    char pad58[0x68 - 0x58];
    FootRecordVec records;  /* 0x68 */
};

struct FootModel {
    char pad00[0x30];
    FootMat matrix;         /* 0x30 */
    char pad70[0x8c - 0x70];
    ModelCtrl *ctrl;        /* 0x8c */
    char pad90[0x104 - 0x90];
    float time;             /* 0x104 */
};

struct FootMotion {
    char pad00[0x58];
    FootModel *model;       /* 0x58 */
};

struct FootOutfit {
    char pad00[4];
    short body;             /* 0x04 */
    short etc[2];           /* 0x06 */
};

struct FootPlayer {
    char pad00[0x154];
    FootOutfit *outfit;     /* 0x154 */
    char pad158[0x5bc - 0x158];
    FootMotion *motion;     /* 0x5bc */
};

struct FootEffects {
    char pad00[0x44];
    int sprite;             /* 0x44 */
};

struct FootGame {
    char pad00[0x70];
    FootPlayer *players[4]; /* 0x70 */
    char pad80[0x90 - 0x80];
    FootEffects *effects;   /* 0x90 */
};

#endif
