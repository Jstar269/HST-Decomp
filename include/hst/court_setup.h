/* The court as its loader (0x0013293c, twin 0x0013df58) fills it: the ground, the people and gimmicks around it and the
   rows of its CSV files. C++ only; names provisional. hst/court.h has the same object as plain words for C sources. */
#ifndef HST_COURT_SETUP_H
#define HST_COURT_SETUP_H

void *operator new(unsigned size);
inline void *operator new(unsigned, void *p) { return p; }

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Mat4 &m) : r0(m.r0), r1(m.r1), r2(m.r2), r3(m.r3) {}
};

struct GrowTag {};

template <class T> struct Vector {
    T *data;
    unsigned size;
    unsigned capacity;
    T &operator[](unsigned i) { return data[i]; }
};

struct ModelData {
    char pad00[8];
    int nodes;              /* 0x08 */
};

/* Model with its motions. */
struct ModelActor {
    char pad00[0x8c];
    ModelData *data;        /* 0x8c */
    char pad90[0xe0 - 0x90];
};

/* Drawable model. */
struct ModelMotor {
    virtual ~ModelMotor();
    virtual void Attach(void *motion);
    char pad04[0xa0 - 4];
};

struct Scale {
    float x, y;
};

/* A person in the gallery. */
struct GalleryPerson {
    char pad00[0x5c];
    Scale scale;            /* 0x5c */
    char pad64[0x68 - 0x64];
    void SetScale(float x, float y)
    {
        scale.x = x;
        scale.y = y;
    }
};

/* A thing on the court that a ball can break. */
struct BreakGimmick {
    char pad000[0x440];
    void *textures;         /* 0x440 */
    ModelMotor *model;      /* 0x444 */
    void *motion;           /* 0x448 */
    char pad44c[0x4c4 - 0x44c];
    Scale scale;            /* 0x4c4 */
    char pad4cc[0x500 - 0x4cc];
    void SetScale(float x, float y)
    {
        scale.x = x;
        scale.y = y;
    }
    void SetModel(ModelMotor *m, void *t)
    {
        textures = t;
        model = m;
    }
};

struct LensFlare {
    char pad00[0x530];
};

/* A matrix as plain numbers. */
struct Placement {
    float xx, xy, xz, xw, yx, yy, yz, yw, zx, zy, zz, zw, tx, ty, tz, tw;
} __attribute__((aligned(16)));

struct Umpire {
    char pad00[0x40];
    void *texture;          /* 0x40 */
    char pad44[0x50 - 0x44];
    Placement place;        /* 0x50 */
    char pad90[0xf0 - 0x90];
};

/* Rows of the CSV files of a court. */
struct CameraTime {
    int time[3];
};

struct GalleryRow {
    int kind;
    int place;
    int unk08;
    int unk0c;
};

struct EscapeRow {
    int unk00[4];
    float unk10;
    float unk14;
    int unk18[3];
};

struct BreakRow {
    int kind;
    int place;
    int angle;              /* degrees */
    int angleRange;         /* a random part of it is added */
};

struct Ground {
    void *vtable;
    ModelActor *model;      /* 0x004 */
    int unk008;
    ModelActor *collision;  /* 0x00c */
    char pad010[0xf8 - 0x10];
    void *textures;         /* 0x0f8 */
    char pad0fc[0x100 - 0xfc];
    void **umpireTextures;  /* 0x100 */
    char pad104[0x350 - 0x104];
    Placement umpirePlace;      /* 0x350 */
    char pad390[0x7a0 - 0x390];
    unsigned char hasUmpire; /* 0x7a0 */
    char pad7a1[0xd20 - 0x7a1];
    int umpireTexture;      /* 0xd20 */
    char padd24[4];
    char dir[0x40];         /* 0xd28 */
    char base[0x5a8];       /* 0xd68 */
    Scale scale;            /* 0x1310 */
    char pad1318[0x1320 - 0x1318];
};

struct CourtLoader {
    char pad0000[0x40];
    Ground ground;          /* 0x0040 */
    unsigned seed;          /* 0x1360 */
    int number;             /* 0x1364 */
    char pad1368[0x1384 - 0x1368];
    Umpire *umpire;         /* 0x1384 */
    LensFlare *flare;       /* 0x1388 */
    char pad138c[0x13b0 - 0x138c];
    Vector<BreakGimmick *> gimmicks; /* 0x13b0 */
    Vector<GalleryPerson *> gallery; /* 0x13bc */
    char pad13c8[4];
    Vector<EscapeRow> escapeRows;    /* 0x13cc */
    Vector<BreakRow> breakRows;      /* 0x13d8 */
    Vector<GalleryRow> galleryRows;  /* 0x13e4 */
    Vector<ModelMotor *> motors;     /* 0x13f0 */
    char pad13fc[0x141e - 0x13fc];
    unsigned char unk141e;
    unsigned char withGimmicks;      /* 0x141f */
    float unk1420;
    float unk1424;
    float unk1428;
    char pad142c[0x1450 - 0x142c];
    Vector<CameraTime> cameraTimes;  /* 0x1450 */
};

#endif
