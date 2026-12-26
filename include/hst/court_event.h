/* The court as its message handler (0x00137940, twin 0x00142f8c) uses it. C++ only; include hst/court_walkers.h first.
   Names provisional; hst/court.h has the same object as plain words for the C sources. */
#ifndef HST_COURT_EVENT_H
#define HST_COURT_EVENT_H

/* Messages of the match, numbered as the sender does. */
enum {
    MESSAGE_4 = 4, MESSAGE_8 = 8, MESSAGE_12 = 12, MESSAGE_14 = 14, MESSAGE_16 = 16, MESSAGE_18 = 18, MESSAGE_19 = 19,
    MESSAGE_20 = 20, MESSAGE_22 = 22, MESSAGE_24 = 24
};

/* A model with a motion; court_walkers.h knows its base as the shadow of a walker. */
struct CourtModel : Shadow {
    char pad04[0xd0 - 4];
    float frame;            /* 0xd0 */
    char padd4[0x370 - 0xd4];
};

/* Something on the court that a ball sets in motion. */
struct CourtProp {
    char pad000[4];
    unsigned char loaded;   /* 0x004 */
    char pad005[0x20 - 5];
    CourtModel model;       /* 0x020 */
    Matrix home;            /* 0x390 */
    int kind;               /* 0x3d0 */
    char pad3d4[4];
    unsigned char visible;  /* 0x3d8 */
    char pad3d9[3];
    int state;              /* 0x3dc */
    char pad3e0[0x445 - 0x3e0];
    unsigned char unk445;
    unsigned char unk446;
};

struct PropShadow {
    char pad00[4];
    unsigned char loaded;   /* 0x04 */
    char pad05[0x18 - 5];
    Shadow *model;          /* 0x18 */
};

template <class T> struct ItemList {
    T *data;
    unsigned size;
    unsigned capacity;
    T &operator[](unsigned i) { return data[i]; }
};

struct SoundEmitter {
    char pad00[0x28];
    int handle;             /* 0x28 */
    char pad2c[4];
};

/* The memory of a vector. */
struct NumberMemory {
    int *data;
    int size;
    unsigned capacity;
    NumberMemory() : data(0), size(0), capacity(0) {}
};

struct NumberList : NumberMemory {
    NumberList(const NumberList &v);
    int *begin() const { return data; }
    int *end() const { return data + size; }
    void shrink(int n, EmptyTag) { size -= n; }
    void drop(int n) { shrink(n, EmptyTag()); }
    void truncate(int n) { drop(n); }
    void clear() { truncate(size); }
    int &operator[](unsigned i) { return data[i]; }
    void reserve(unsigned n);
    void swap(NumberList &v)
    {
        Swap(capacity, v.capacity);
        Swap(data, v.data);
        Swap(size, v.size);
    }
    void Destroy();
    /* Swaps the contents with `v` and frees what `v` had: called on a temporary, whose destructor does the last part
       in the original. */
    void GiveTo(NumberList &v)
    {
        swap(v);
        Destroy();
    }
};

struct PointMemory {
    Vec4 *data;
    unsigned size;
    unsigned capacity;
    PointMemory() : data(0), size(0), capacity(0) {}
};

struct PointList : PointMemory {
    PointList(const PointList &v);
    Vec4 *begin() const { return data; }
    Vec4 *end() const { return data + size; }
    void drop(unsigned n);
    void truncate(unsigned n) { drop(n); }
    void clear() { truncate(size); }
    void reserve(unsigned n);
    void swap(PointList &v)
    {
        Swap(capacity, v.capacity);
        Swap(data, v.data);
        Swap(size, v.size);
    }
    void Destroy();
    /* Swaps the contents with `v` and frees what `v` had: called on a temporary, whose destructor does the last part
       in the original. */
    void GiveTo(PointList &v)
    {
        swap(v);
        Destroy();
    }
};

/* Packed flags. */
struct FlagList {
    unsigned *words;
    unsigned count;
    unsigned capacity;
    void reset()
    {
        for (int i = 0; i < count; i++)
            words[(unsigned)i >> 5] &= ~(1 << (i & 31));
    }
};

struct LightColor {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct DirectionLight {
    LightColor dir;
    LightColor color;
};

struct CourtSuns {
    DirectionLight sun[2];
};

struct CourtLight {
    LightColor ambient;
    CourtSuns suns;
};

struct CourtState {
    char pad0000[0x188];
    ItemList<CourtProp *> props;         /* 0x0188 */
    ItemList<PropShadow *> propShadows;  /* 0x0194 */
    char pad01a0[0x914 - 0x1a0];
    ItemList<SoundEmitter> emitters;     /* 0x0914 */
    char pad0920[0xe30 - 0x920];
    CourtLight light[3];                 /* 0x0e30 */
    char pad0f20[0x1360 - 0xf20];
    Random random;                       /* 0x1360 */
    int number;                          /* 0x1364 */
    unsigned char active;                /* 0x1368 */
    char pad1369[0x1374 - 0x1369];
    int sound1374;
    int unk1378;
    int sound137c;
    int sound1380;
    char pad1384[0x138c - 0x1384];
    ItemList<Walker *> walkers;          /* 0x138c */
    char pad1398[0x13fc - 0x1398];
    NumberList marks;                    /* 0x13fc */
    FlagList hits;                       /* 0x1408 */
    char pad1414[0x1418 - 0x1414];
    int phase;                           /* 0x1418 */
    unsigned char unk141c;
    unsigned char unk141d;
    char pad141e[0x142c - 0x141e];
    unsigned char unk142c;
    PointList points;                    /* 0x1430 */
    char pad143c[4];
    unsigned char unk1440;
    int unk1444;
    char pad1448[0x145c - 0x1448];
    int unk145c;
    CourtLight savedLight;               /* 0x1460 */
    unsigned char unk14b0;
    unsigned char dimmed;                /* 0x14b1 */
    char pad14b2[0x14b8 - 0x14b2];
    unsigned char unk14b8;
    unsigned char unk14b9;
};

/* The settings of the match with the fields the court asks for. */
struct CourtRules : GameSettings {
    char pad46[0x61 - 0x46];
    unsigned char unk61;
    char pad62[0x84 - 0x62];
    unsigned char unk84;
    unsigned char unk85;
};

static inline const CourtRules *MatchRules() { return static_cast<const CourtRules *>(GAME_SETTINGS); }

struct CourtClock {
    char pad00[0x58];
    int frame;              /* 0x58 */
};

struct CourtGame {
    char pad00[0x9c];
    CourtClock *clock;      /* 0x9c */
};

#endif
