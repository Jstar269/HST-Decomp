/* The court as its per-frame update uses it: the ground, the props that a ball sets in motion, the people and things
   around it and its sounds; hst/court_setup.h, hst/court_event.h and hst/court.h have the views of the other sources.
   C++ only. */
#ifndef HST_COURT_UPDATE_H
#define HST_COURT_UPDATE_H

#include "hst/bitvec.h"
#include "hst/court_actor.h"

struct Tag {};

template <class T> struct List {
    T *data;
    unsigned count;
    unsigned capacity;
    unsigned size() const { return count; }
    T &operator[](unsigned i) { return data[i]; }
};

struct IntList {
    int *data;
    unsigned size;
    unsigned capacity;
    void shrink(int n, Tag) { size -= n; }
    void truncate(int n) { shrink(n, Tag()); }
    void clear() { truncate(size); }
};

/* A model whose motion runs by itself. */
struct ScenePart {
    char pad00[4];
    unsigned char loaded;           /* 0x04 */
    char pad05[0x20 - 5];
    ActorModel model;               /* 0x20 */
};

/* Something on the court that a ball sets in motion: the model before and after it was hit. */
struct CourtProp {
    char pad000[4];
    unsigned char loaded;           /* 0x004 */
    char pad005[0x20 - 5];
    ActorModel model;               /* 0x020 */
    ActorModel after;               /* 0x1d0 */
    char pad380[0x390 - 0x380];
    Mat4 home;                      /* 0x390 */
    int kind;                       /* 0x3d0 */
    int number;                     /* 0x3d4 */
    unsigned char hit;              /* 0x3d8 */
    char pad3d9[3];
    int state;                      /* 0x3dc */
    unsigned char solid;            /* 0x3e0 */
    char pad3e1[0x434 - 0x3e1];
    int joint[4];                   /* 0x434 */
    char pad444;
    unsigned char unk445;
    unsigned char unk446;
};

struct PropShadow {
    char pad00[4];
    unsigned char loaded;           /* 0x04 */
    char pad05[0x18 - 5];
    ActorModel *model;              /* 0x18 */
};

/* A row of the court's sounds. */
struct SoundRow {
    char pad00[0xc];
    int waitMin;                    /* 0x0c */
    int waitMax;                    /* 0x10 */
    int repeats;                    /* 0x14 */
    unsigned char always;           /* 0x18 */
    char pad19[3];
    int sound;                      /* 0x1c */
    float nearRange;                /* 0x20 */
    float farRange;                 /* 0x24 */
};

struct SoundEmitter {
    Vec4 pos;                       /* 0x00 */
    float volume;                   /* 0x10 */
    int row;                        /* 0x14 */
    int frame;                      /* 0x18 */
    int wait;                       /* 0x1c */
    int played;                     /* 0x20 */
    unsigned char waiting;          /* 0x24 */
    char pad25[3];
    int handle;                     /* 0x28 */
    char pad2c[4];
};

/* The things around the court that the debug switches can hide. */
struct CourtWalker {
    char pad000[0x436];
    unsigned char shown;            /* 0x436 */
};
struct CourtProp1398 {
    char pad00[0x54];
    unsigned char shown;            /* 0x54 */
};
struct CourtArea {
    char pad000[0x249];
    unsigned char shown;            /* 0x249 */
};
struct CourtGimmick {
    char pad000[0x466];
    unsigned char shown;            /* 0x466 */
};
struct CourtGuest {
    char pad00[0x4c];
    unsigned char shown;            /* 0x4c */
};
struct CourtUmpire {
    char pad00[0xcc];
    unsigned char shown;            /* 0xcc */
};
struct LensFlare;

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

struct CourtRandom {
    unsigned state;

    unsigned Next()
    {
        state = state * 0x343fd + 0x269ec3;
        return (state >> 16) & 0x7fff;
    }
    int Below(int n) { return (int)Next() % n; }
    /* From 0 up to max - min - 1 */
    int Below(const int &max, const int &min) { int n = (int)Next(); return n % (max - min); }
};

struct Ground;

struct CourtStage {
    char pad0000[0x40];
    char ground[4];                      /* 0x0040 */
    ActorModel *model;                   /* 0x0044 */
    unsigned char animated;              /* 0x0048 */
    char pad0049[0x68 - 0x49];
    List<ActorModel *> parts;            /* 0x0068 */
    char pad0074[0x164 - 0x74];
    List<ScenePart *> scenery;           /* 0x0164 */
    char pad0170[0x17c - 0x170];
    List<ScenePart *> people;            /* 0x017c */
    List<CourtProp *> props;             /* 0x0188 */
    List<PropShadow *> propShadows;      /* 0x0194 */
    char pad01a0[0x7f0 - 0x1a0];
    List<Vec4> lamps;                    /* 0x07f0 */
    char pad07fc[0x908 - 0x7fc];
    List<SoundRow> soundRows;            /* 0x0908 */
    List<SoundEmitter> emitters;         /* 0x0914 */
    char pad0920[0xd5c - 0x920];
    unsigned char scrolls;               /* 0x0d5c */
    char pad0d5d[0xe30 - 0xd5d];
    CourtLight light[3];                 /* 0x0e30 */
    char pad0f20[0x1360 - 0xf20];
    CourtRandom random;                  /* 0x1360 */
    int number;                          /* 0x1364 */
    unsigned char active;                /* 0x1368 */
    char pad1369[0x1374 - 0x1369];
    int lampSound;                       /* 0x1374 */
    int unk1378;
    int propSound;                       /* 0x137c */
    int propSound2;                      /* 0x1380 */
    CourtUmpire *umpire;                 /* 0x1384 */
    LensFlare *flare;                    /* 0x1388 */
    List<CourtWalker *> walkers;         /* 0x138c */
    List<CourtProp1398 *> walkerShadows; /* 0x1398 */
    List<CourtArea *> areas;             /* 0x13a4 */
    List<CourtGimmick *> gimmicks;       /* 0x13b0 */
    List<CourtGuest *> gallery;          /* 0x13bc */
    unsigned char started;               /* 0x13c8 */
    char pad13c9[0x13fc - 0x13c9];
    IntList marks;                       /* 0x13fc */
    BitVec lit;                          /* 0x1408 */
    unsigned char showGallery;           /* 0x1414 */
    unsigned char showThings;            /* 0x1415 */
    char pad1416[2];
    int phase;                           /* 0x1418 */
    unsigned char lampsChange;           /* 0x141c */
    unsigned char effectsReady;          /* 0x141d */
    unsigned char unk141e;
    char pad141f[0x143c - 0x141f];
    int frame;                           /* 0x143c */
    unsigned char firstHit;              /* 0x1440 */
    char pad1441[3];
    int hits;                            /* 0x1444 */
    char pad1448[0x1460 - 0x1448];
    CourtLight savedLight;               /* 0x1460 */
    unsigned char switched;              /* 0x14b0 */
    unsigned char dimmed;                /* 0x14b1 */
    unsigned char dimming;               /* 0x14b2 */
    int dimFrame;                        /* 0x14b4 */
    unsigned char unk14b8;
    unsigned char changed;               /* 0x14b9 */
};

#endif
