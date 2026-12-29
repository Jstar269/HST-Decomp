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

/* Out-of-line functions of the two vectors. */
#ifdef HST_SHARING_MAIN
#define FOOT_RECORDS_SHRINK FUN_000f2f88
#define FOOT_RECORDS_DTOR FUN_000f2f98
#define FOOT_PRINTS_DTOR FUN_000f2ed8
#else
#define FOOT_RECORDS_SHRINK FUN_000ed8c0
#define FOOT_RECORDS_DTOR FUN_000ed8d0
#define FOOT_PRINTS_DTOR FUN_000ed810
#endif

struct FootGrowTag {};
struct FootRecordVec;
struct FootRecordRep;
struct FootPrintRep;
extern "C" {
void FOOT_RECORDS_GROW(FootRecordVec *, const FootRecord *, FootGrowTag);
void FOOT_RECORDS_SHRINK(FootRecordVec *, unsigned, FootGrowTag);
void FOOT_RECORDS_DTOR(FootRecordRep *, int);
void FOOT_PRINTS_DTOR(FootPrintRep *, int);
}

/* Iterator of the vectors below. */
template <class T>
struct FootIter {
    T *p;
    FootIter(T *q) : p(q) {}
    T *operator->() const { return p; }
    FootIter &operator++() { ++p; return *this; }
};
template <class T>
inline bool operator==(const FootIter<T> &a, const FootIter<T> &b) { return a.p == b.p; }
template <class T>
inline bool operator!=(const FootIter<T> &a, const FootIter<T> &b) { return !(a == b); }

struct FootRecordRep {
    FootRecord *data;
    unsigned size;
    unsigned cap;
    ~FootRecordRep() { FOOT_RECORDS_DTOR(this, 0); }
};

struct FootRecordVec : FootRecordRep {
    FootIter<FootRecord> begin() const { return FootIter<FootRecord>(data); }
    FootIter<FootRecord> end() { return FootIter<FootRecord>(data + size); }
    void clear() { FOOT_RECORDS_SHRINK(this, size, FootGrowTag()); }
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

struct FootBatch {
    virtual ~FootBatch();
};

/* One print on the court. */
struct FootPrint {
    char pad00[0x40];
    FootBatch *batch;       /* 0x40 its vertices */
    int kind;               /* 0x44 which sprite; 6: not in use */
    char pad48[0x60 - 0x48];
};

struct FootPrintRep {
    FootPrint *data;
    unsigned size;
    unsigned cap;
    ~FootPrintRep() { FOOT_PRINTS_DTOR(this, 0); }
};

struct FootPrintVec : FootPrintRep {
    FootPrint &operator[](unsigned i) { return data[i]; }
    FootIter<FootPrint> begin() const { return FootIter<FootPrint>(data); }
    FootIter<FootPrint> end() { return FootIter<FootPrint>(data + size); }
};

enum { FOOT_PRINTS = 16, FOOT_KIND_NONE = 6 };

/* Base class (constructor 0x1f06c). */
struct B_0001f06c {
    const void *vtable;
    char pad04[0x40 - 4];
    ~B_0001f06c();
};

struct FootprintMgr : B_0001f06c {
    FootSprite *sprites[6]; /* 0x40 the print of each player, then two shared ones */
    FootPrintVec prints;    /* 0x58 */
    FootPrint *current;     /* 0x64 */
    FootRecordVec records;  /* 0x68 */
    ~FootprintMgr();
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
