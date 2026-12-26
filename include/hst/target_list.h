/* Talk and event targets of the lobby stage: the target interface, the vector of target pointers with its
   iterator, and the "nearest target" search over it. C++ only. The including source names the out-of-line
   template instances of its module with the TARGET_* macros below before the include. */
#ifndef HST_TARGET_LIST_H
#define HST_TARGET_LIST_H

#include "hst/vec4_math.h"

/* Mat4 with the memberwise copy the compiler expands row by row. */
struct ViewMatrix {
    Vec4 r0, r1, r2, r3;
    ViewMatrix() {}
    ViewMatrix(const ViewMatrix &o) : r0(o.r0), r1(o.r1), r2(o.r2), r3(o.r3) {}
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual const Vec4 *GetPos();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int Type();
    char pad04[0x34 - 0x04];
    int row;                    /* 0x34 table position of what the target offers */
    int col;                    /* 0x38 */
    char pad3c[0x50 - 0x3c];
    float radius;               /* 0x50 */
};

struct TargetIter {
    Target **p;
    TargetIter() {}
    TargetIter(Target **q) : p(q) {}
};
inline bool operator==(const TargetIter &a, const TargetIter &b) { return a.p == b.p; }
inline bool operator!=(const TargetIter &a, const TargetIter &b) { return !(a == b); }

struct InputTag {};
struct ForwardTag : InputTag {};
struct EraseTag {};

struct TargetList;

extern "C" {
void TARGET_INIT_RANGE(TargetList *, Target **, Target **, ForwardTag);
void TARGET_ERASE_RANGE(TargetList *, Target **, Target **, EraseTag);
void TARGET_LIST_DTOR(TargetList *, int);
TargetIter TARGET_ITER_COPY(const TargetIter &);
bool TARGET_ITER_NE(const TargetIter *, const TargetIter *);
TargetIter *TARGET_ITER_INC(TargetIter *);
Target *const &TARGET_ITER_GET(TargetIter *);
TargetIter *TARGET_ITER_SET(TargetIter *, const TargetIter *);
bool TARGET_CLOSER(const Vec4 *, Target *, Target *);
}

struct TargetList {
    Target **data;
    int size;
    unsigned cap;

    TargetList() {}
    TargetList(const TargetList &o) : data(0), size(0), cap(0)
    {
        assign(o.data, o.data + o.size);
    }
    void assign(Target **first, Target **last) { init(first, last); }
    void init(Target **first, Target **last) { TARGET_INIT_RANGE(this, first, last, ForwardTag()); }
    TargetIter begin() { return TargetIter(data); }
    TargetIter end() { return TargetIter(data + size); }
    int Size() const { return size; }
    bool Empty() const { return size == 0; }
    void erase(TargetIter first, TargetIter last) { erase(first.p, last.p); }
    void erase(Target **first, Target **last) { TARGET_ERASE_RANGE(this, first, last, EraseTag()); }
};

struct TalkGroup {
    int pad00;
    int busy;                   /* 0x04 */
};

/* The lobby stage as its target sources see it. */
struct LobbyStage {
    char pad00[0x40];
    TargetList targets;         /* 0x40 */
    char pad4c[0x94 - 0x4c];
    Target *partner;            /* 0x94 the target the player talks to */
    char pad98[0xc4 - 0x98];
    int mode;                   /* 0xc4 */
    char padc8[0xf1 - 0xc8];
    unsigned char nameShown;    /* 0xf1 */
    unsigned char targetFound;  /* 0xf2 */
    unsigned char hidden;       /* 0xf3 */
    char padf4[0xf7 - 0xf4];
    unsigned char locked;       /* 0xf7 */
    char padf8;
    unsigned char talking;      /* 0xf9 */
    char padfa[0xfe - 0xfa];
    unsigned char appealing;    /* 0xfe */
    char padff[0x114 - 0xff];
    char finished;              /* 0x114 */
    char pad115[0x15c - 0x115];
    TalkGroup *group;           /* 0x15c */
    char pad160[0x17c - 0x160];
    int kind;                   /* 0x17c kind of target the stage looks for */
};

/* Compares two targets by their distance to a point. */
struct CloserTo {
    Vec4 point;
    CloserTo(const Vec4 &p) : point(p) {}
};

inline TargetIter MinElementRange(TargetIter first, TargetIter last, CloserTo closer)
{
    TargetIter best = TARGET_ITER_COPY(first);
    if (TARGET_ITER_NE(&first, &last)) {
        TARGET_ITER_INC(&first);
        while (TARGET_ITER_NE(&first, &last)) {
            if (TARGET_CLOSER(&closer.point, TARGET_ITER_GET(&first), TARGET_ITER_GET(&best)))
                TARGET_ITER_SET(&best, &first);
            TARGET_ITER_INC(&first);
        }
    }
    return TARGET_ITER_COPY(best);
}

/* std::min_element: the first of the elements that no other one precedes. It takes the addresses of the caller's
   temporaries: with references their stack slots come out in another order. */
inline TargetIter MinElement(TargetIter *first, TargetIter *last, CloserTo *closer)
{
    return MinElementRange(*first, *last, *closer);
}

/* The target nearest to a point. */
inline TargetIter Nearest(TargetList &list, const Vec4 &point)
{
    return MinElement(&TargetIter(list.begin()), &TargetIter(list.end()), &CloserTo(point));
}

#endif
