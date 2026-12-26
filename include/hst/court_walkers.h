/* Court owner seen by the four sources that put one or two walkers (animals and people beside the court) on free
   places: random numbers, the shuffled list of places and the vectors of walkers and shadows. C++ only. */
#ifndef HST_COURT_WALKERS_H
#define HST_COURT_WALKERS_H

#include "hst/court_spawn.h"
#include "hst/ground_dim.h"

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the helpers have other addresses there. */
#ifdef HST_SHARING_MAIN
#define PlacesInsert FUN_00147d14
#define PlacesDestroy FUN_000550a0
#define WalkerInit FUN_00235790
#define WalkerPlace FUN_002362ec
#define WalkersGrow FUN_00148024
#define ShadowInit FUN_000559f4
#define ShadowSetMatrix FUN_00055b64
#define ShadowsGrow FUN_00147f10
#define PropInit FUN_0024eecc
#define PropSetup FUN_0024ffa0
#define PropsGrow FUN_001480d0
#define AreaInit FUN_0025b7a8
#define AreaSetup FUN_0025bc70
#define AreasGrow FUN_0014817c
#define CourtAdd FUN_0001ef34
#define DOUBLE_ABS FUN_0000b184
#define UNIT_MATRIX DAT_002cc260
#define GAME_SETTINGS DAT_003e1e84
#else
#define PlacesInsert FUN_0013c6c8
#define PlacesDestroy FUN_00054554
#define WalkerInit FUN_0022621c
#define WalkerPlace FUN_00226d78
#define WalkersGrow FUN_0013c9d8
#define ShadowInit FUN_00054ed4
#define ShadowSetMatrix FUN_00055044
#define ShadowsGrow FUN_0013c8c4
#define PropInit FUN_0023ed34
#define PropSetup FUN_0023fe08
#define PropsGrow FUN_0013ca84
#define AreaInit FUN_0024b5a0
#define AreaSetup FUN_0024ba68
#define AreasGrow FUN_0013cb30
#define CourtAdd FUN_0001f21c
#define DOUBLE_ABS FUN_0000b16c
#define UNIT_MATRIX DAT_002bc410
#define GAME_SETTINGS DAT_00338b44
#endif

#pragma inline_depth(8)

enum {
    PLACES = 18, PLACE_COLUMNS = 3, LAST_NEAR_PLACE = 8, WALKER_SIZE = 1136, SHADOW_SIZE = 160, PROP_SIZE = 816,
    AREA_SIZE = 640
};

#define YARD 0.9144f
#define COURT_HALF_WIDTH (4.5f * YARD)
#define COURT_HALF_LENGTH (13.0f * YARD)
#define PLACE_WIDTH 2.7432f
#define PLACE_LENGTH (COURT_HALF_LENGTH / 3.0f)
#define NET_CLEARANCE 1.0f
#define END_CLEARANCE 1.5f

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    Vec4 &operator=(const Vec4 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }
} __attribute__((aligned(16)));

struct Matrix {
    Vec4 row0, row1, row2, row3;
    Matrix() {}
    Matrix(const Matrix &m) : row0(m.row0), row1(m.row1), row2(m.row2), row3(m.row3) {}
};

struct Shadow {
    virtual ~Shadow();
    virtual void SetModel(void *model);
};

struct Walker {
    char pad000[0x410];
    int unk410;
    Shadow *shadow;         /* 0x414 */
    void *model;            /* 0x418 */
    void SetShadow(Shadow *s, int a)
    {
        unk410 = a;
        shadow = s;
    }
};

struct Random {
    unsigned state;         /* 0x00 */

    unsigned Next()
    {
        state = state * 0x343fd + 0x269ec3;
        return (state >> 16) & 0x7fff;
    }
    int Below(int n) { return (int)Next() % n; }
    unsigned operator()(unsigned n) { return Next() % n; }
    float Range(float low, float high) { return low + (high - low) * (Next() * (1.0f / 32768.0f)); }
};

struct PlaceIter {
    int *p;
    PlaceIter() {}
    PlaceIter(int *q) : p(q) {}
    int &operator*() const { return *p; }
    PlaceIter &operator++() { ++p; return *this; }
    PlaceIter &operator--() { --p; return *this; }
    PlaceIter &operator+=(int n) { p += n; return *this; }
    PlaceIter operator+(int n) const
    {
        PlaceIter r = *this;
        return r += n;
    }
};
inline int operator-(const PlaceIter &a, const PlaceIter &b) { return a.p - b.p; }
inline bool operator<(const PlaceIter &a, const PlaceIter &b) { return a.p < b.p; }

struct PlaceVector;
struct WalkerVector;
struct ShadowVector;
struct WalkerCourt;

extern "C" {
void PlacesInsert(PlaceVector *, const int *first, const int *last, EmptyTag);
void PlacesDestroy(PlaceVector *, int);
void WalkersGrow(WalkerVector *, Walker *const *, EmptyTag);
void ShadowsGrow(ShadowVector *, Shadow *const *, EmptyTag);
void PropsGrow(PropObjVec *, PropObj *const *, EmptyTag);
void AreasGrow(AreaObjVec *, AreaObj *const *, EmptyTag);
}

struct PlaceVector {
    int *data;
    int size;
    int capacity;

    PlaceVector(const int *first, const int *last) : data(0), size(0), capacity(0)
    {
        EmptyTag tag;
        PlacesInsert(this, first, last, tag);
    }
    void Destroy() { PlacesDestroy(this, 0); }
    PlaceIter begin() { return PlaceIter(data); }
    PlaceIter end() { return PlaceIter(data + size); }
    int &operator[](unsigned i) { return data[i]; }
};

struct WalkerVector {
    Walker **data;
    unsigned size;
    unsigned capacity;

    void grow(Walker *const &x) { WalkersGrow(this, &x, EmptyTag()); }
    void push_back(Walker *const &x)
    {
        if (size < capacity) {
            ++size;
            data[size - 1] = x;
        } else {
            grow(x);
        }
    }
};

struct ShadowVector {
    Shadow **data;
    unsigned size;
    unsigned capacity;

    void grow(Shadow *const &x) { ShadowsGrow(this, &x, EmptyTag()); }
    void push_back(Shadow *const &x)
    {
        if (size < capacity) {
            ++size;
            data[size - 1] = x;
        } else {
            grow(x);
        }
    }
};

inline void GrowProps(PropObjVec *v, PropObj *const &x) { PropsGrow(v, &x, EmptyTag()); }

inline void PropObjVec::push_back(PropObj *const &x)
{
    if (size < capacity) {
        ++size;
        data[size - 1] = x;
    } else {
        GrowProps(this, x);
    }
}

/* The areas have a longer way to the grow function than the other vectors: every level has a tag of its own. */
inline void GrowAreas3(AreaObjVec *v, AreaObj *const &x, EmptyTag) { AreasGrow(v, &x, EmptyTag()); }
inline void GrowAreas2(AreaObjVec *v, AreaObj *const &x, EmptyTag) { GrowAreas3(v, x, EmptyTag()); }
inline void GrowAreas1(AreaObjVec *v, AreaObj *const &x, EmptyTag) { GrowAreas2(v, x, EmptyTag()); }
inline void GrowAreas(AreaObjVec *v, AreaObj *const &x) { GrowAreas1(v, x, EmptyTag()); }

inline void AreaObjVec::push_back(AreaObj *const &x)
{
    if (size < capacity) {
        unsigned idx = ++size - 1;
        data[idx] = x;
    } else {
        GrowAreas(this, x);
    }
}

struct RecordTable {
    PropRecord *data;
    unsigned size;

    PropRecord &operator[](unsigned i) { return data[i]; }
};

struct WalkerCourt {
    char pad0000[0x138];
    int unk138;
    char pad013c[0x1350 - 0x13c];
    float unk1350;          /* 0x1350 copied into an area object */
    float unk1354;          /* 0x1354 */
    char pad1358[0x1360 - 0x1358];
    Random random;          /* 0x1360 */
    char pad1364[0x138c - 0x1364];
    WalkerVector walkers;   /* 0x138c */
    PropObjVec props;       /* 0x1398 */
    AreaObjVec areas;       /* 0x13a4 */
    char pad13b0[0x13cc - 0x13b0];
    RecordTable records;    /* 0x13cc */
    char pad13d4[0x13f0 - 0x13d4];
    ShadowVector shadows;   /* 0x13f0 */
};

struct GameSettings {
    char pad00[0x45];
    unsigned char allPlaces; /* 0x45 */
};

extern "C" {
extern GameSettings *GAME_SETTINGS;
extern const Matrix UNIT_MATRIX;
double DOUBLE_ABS(double);
void CourtAdd(WalkerCourt *, void *object);
Walker *WalkerInit(void *mem, int group, int kind);
void WalkerPlace(Walker *, const Vec4 &position);
Shadow *ShadowInit(void *mem);
void ShadowSetMatrix(Shadow *, const Matrix *);
PropObj *PropInit(void *mem, int id);
void PropSetup(PropObj *, int, int, int, float, float, int, int);
AreaObj *AreaInit(void *mem, int kind);
void AreaSetup(AreaObj *, const Vec4 &high, const Vec4 &low);
}

void *operator new(unsigned size);

inline float Abs(float x) { return (float)DOUBLE_ABS(x); }

template <class T> inline void Swap(T &a, T &b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <class It> inline void IterSwap(It a, It b)
{
    Swap(*a, *b);
}

template <class It, class Rng> inline void random_shuffle(It first, It last, Rng &rng)
{
    int n = last - first;
    if (n > 1) {
        --last;
        for (; first < last; ++first, --n)
            IterSwap(first, first + rng(n));
    }
}

inline Walker *NewWalker(int group, int kind)
{
    Walker *mem = (Walker *)operator new(WALKER_SIZE);
    if (mem != 0)
        mem = WalkerInit(mem, group, kind);
    return mem;
}

inline Shadow *NewShadow()
{
    Shadow *mem = (Shadow *)operator new(SHADOW_SIZE);
    if (mem != 0)
        mem = ShadowInit(mem);
    return mem;
}

inline void SetRange(AreaObj *area, float a, float b)
{
    area->unk24c = a;
    area->unk250 = b;
}

inline AreaObj *NewArea(int kind)
{
    AreaObj *mem = (AreaObj *)operator new(AREA_SIZE);
    if (mem != 0)
        mem = AreaInit(mem, kind);
    return mem;
}

inline PropObj *NewProp(RecordTable &records, int i)
{
    PropObj *mem = (PropObj *)operator new(PROP_SIZE);
    if (mem != 0)
        mem = PropInit(mem, records[i].id);
    return mem;
}

/* Index of the place of walker i: of two walkers the second one stands on the other side of the net. */
inline int PickPlace(PlaceVector &places, int i, int count)
{
    if (i == 0)
        return i;
    if (i == 1 && count < 3) {
        int k = 1;
        if (places[0] <= LAST_NEAR_PLACE) {
            for (; k < PLACES; k++) {
                if (places[k] > LAST_NEAR_PLACE)
                    break;
            }
            return k;
        } else {
            for (; k < PLACES; k++) {
                if (places[k] <= LAST_NEAR_PLACE)
                    break;
            }
        }
        return k;
    }
    return i;
}

#endif
