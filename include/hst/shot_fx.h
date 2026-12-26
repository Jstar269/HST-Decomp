/* The effects of a shot: the trail behind the ball, the rings left at its place, the lamp and the shot sounds.
   Written from the accesses; names provisional. */
#ifndef HST_SHOT_FX_H
#define HST_SHOT_FX_H

#include "hst/bounce_mark.h"

struct FxObject { virtual ~FxObject(); };

struct FxLamp {
    virtual ~FxLamp();
    char pad04[0x61 - 4];
    unsigned char on;           /* 0x61 */
};

/* The ball glow that follows the ball. */
struct FxGlow {
    virtual ~FxGlow();
    char pad04[0xb0 - 4];
    unsigned char rally;        /* 0xb0 */
    char padb1[0xd0 - 0xb1];
    unsigned char active;       /* 0xd0 */
};

/* The ribbon behind the ball. */
struct FxTrail {
    virtual ~FxTrail();
    char pad04[0x5c - 4];
    float alpha;                /* 0x5c */
};

#pragma pack(1)
/* A matrix row with a by-value assignment (its copies are byte loops). */
struct FxRow;
typedef FxRow FxRowArg __attribute__((aligned(16)));
struct FxRow {
    float x, y, z, w;
    FxRow() {}
    FxRow &operator=(FxRowArg o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};
struct FxMat4 { FxRow r0, r1, r2, r3; } __attribute__((aligned(16)));
#pragma pack()

/* One ring left where the ball was (0x3a0 bytes). */
struct FxRing {
    virtual ~FxRing();
    char pad004[0x40 - 4];
    float life;                 /* 0x040 */
    char pad044[0x340 - 0x44];
    FxMat4 place;               /* 0x340 */
    char pad380[0x390 - 0x380];
    float alpha;                /* 0x390 */
    char pad394[0x3a0 - 0x394];
};

struct FxTag {};

template <class T> struct FxIter {
    T *at;
    FxIter(T *p) : at(p) {}
    T *Get() const { return at; }
    T &operator*() const { return *at; }
    FxIter &operator++() { ++at; return *this; }
    bool operator==(const FxIter &o) const { return Get() == o.Get(); }
    bool operator!=(const FxIter &o) const { return !(*this == o); }
};

/* The game's vector of pointers. The bound is read through count() and the clearing through an int, as the original
   code does; the unnamed tag argument takes a stack slot. */
template <class T> struct FxList {
    T *data;
    unsigned size;
    unsigned capacity;
    unsigned count() const { return size; }
    unsigned room() const { return capacity; }
    T &operator[](unsigned i) { return data[i]; }
    FxIter<T> begin() { return FxIter<T>(data); }
    FxIter<T> end() { return FxIter<T>(data + size); }
    void clear(FxTag = FxTag())
    {
        int n = (int)size;
        size -= n;
    }
};

struct FxContext;

struct ShotFx {
    virtual ~ShotFx();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Setup(MarkVec4 *from, MarkVec4 *to, int id, void *params);
    virtual void Link(int a, int b, int c);
    virtual void v8();
    virtual void v9();
    virtual void Follow(const MarkVec4 &from, const MarkVec4 &to);
    char pad004[0x40 - 4];
    FxObject *unk40;            /* 0x040 */
    FxObject *unk44;            /* 0x044 */
    FxLamp *lamp;               /* 0x048 */
    char pad04c[0xc4 - 0x4c];
    int kind;                   /* 0x0c4 */
    char pad0c8[0x180 - 0xc8];
    FxGlow *glow;               /* 0x180 */
    int unk184;
    FxTrail *trail;             /* 0x188 */
    int unk18c;
    FxContext *context;         /* 0x190 */
    MarkEffect *effect;         /* 0x194 */
    unsigned char effectOn;     /* 0x198 */
    char pad199[3];
    int frames;                 /* 0x19c, since the shot */
    float startZ;               /* 0x1a0, tells the side of the net where the shot began */
    int framesOver;             /* 0x1a4, frames beyond the net */
    FxList<FxRing *> rings;     /* 0x1a8 */
    FxList<FxObject *> hits;    /* 0x1b4 */
    unsigned char hitOn;        /* 0x1c0 */
    char pad1c1[0x1c8 - 0x1c1];
    int hitCount;               /* 0x1c8 */
    int variant;                /* 0x1cc, 0 to 2 */
};

#endif
