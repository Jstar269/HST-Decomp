/* The ground of a court as the loader of its models fills it (0x00143104, twin 0x0014e8ac): the lists of the props, the
   people and the other objects, the places of the players and the classes of the models and motions. hst/court_setup.h
   has the ground as the court's own loader sees it, hst/court_update.h the props while they move. C++ only. */
#ifndef HST_GROUND_LOAD_H
#define HST_GROUND_LOAD_H

inline void *operator new(unsigned, void *p) { return p; }

extern "C" {
void *FUN_00000bcc(unsigned size);      /* operator new */
}

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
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
    unsigned Size() const { return size; }
    T &operator[](unsigned i) { return data[i]; }
};

struct Skeleton;
struct MotionData;

/* A file with a model. */
struct ModelFile {
    char *name;             /* 0x00 */
    int unk04;
    void *data;             /* 0x08 */
    char pad0c[0x30 - 0xc];
    ModelFile();
    static void *operator new(unsigned size) { return FUN_00000bcc(size); }
    ~ModelFile();
};

/* A file with a motion. */
struct Motion {
    MotionData *data;       /* 0x00 */
    int nodes;              /* 0x04 */
    float length;           /* 0x08 */
    int unk0c;
    Motion();
    static void *operator new(unsigned size) { return FUN_00000bcc(size); }
    ~Motion();
};

/* A file with moving textures. */
struct TextureMotion {
    int unk00[2];
    int count;              /* 0x08 */
    int unk0c[2];
    TextureMotion(const char *path, ModelFile *model, const char *dir, int, const char *oldName, const char *newName,
                  const char *newName2);
    static void *operator new(unsigned size) { return FUN_00000bcc(size); }
    ~TextureMotion();
};

struct Rig {
    char pad00[8];
    Skeleton *skeleton;     /* 0x08 */
};

/* A model that does not move. */
struct ModelMotor {
    ModelMotor();
    static void *operator new(unsigned size) { return FUN_00000bcc(size); }
    virtual ~ModelMotor();
    virtual void Attach(ModelFile *file);
    char pad04[0xa0 - 4];
};

/* A flat model of a person in the gallery. */
struct ModelActor {
    ModelActor();
    static void *operator new(unsigned size) { return FUN_00000bcc(size); }
    virtual ~ModelActor();
    virtual void Attach(ModelFile *file);
    char pad04[0xe0 - 4];
};

/* A model with motions. */
struct MovingModel {
    MovingModel();
    static void *operator new(unsigned size) { return FUN_00000bcc(size); }
    virtual ~MovingModel();
    virtual void Attach(ModelFile *file);
    char pad004[0x8c - 4];
    Rig *rig;               /* 0x08c */
    char pad090[0x1b0 - 0x90];
    int FindBone(const char *name) const;
} __attribute__((aligned(16)));

/* Something on the court with a model and up to four motions; a prop also has the model it becomes when a ball hits it. */
struct GroundProp {
    int number;             /* 0x000 the number in the name */
    unsigned char loaded;   /* 0x004 the first motion is there */
    Motion motion;          /* 0x008 */
    MovingModel model;      /* 0x020 */
    MovingModel after;      /* 0x1d0 */
    Motion afterMotion;     /* 0x380 */
    Mat4 home;              /* 0x390 */
    int kind;               /* 0x3d0 PROP_ */
    int panel;              /* 0x3d4 */
    unsigned char hit;      /* 0x3d8 */
    int state;              /* 0x3dc */
    unsigned char solid;    /* 0x3e0 there is a motion for the time after the hit */
    unsigned char loaded2, loaded3, loaded4;    /* 0x3e1 */
    Motion motion2, motion3, motion4;           /* 0x3e4 */
    TextureMotion *textures;    /* 0x414 */
    Vec4 center;            /* 0x420 */
    float radius;           /* 0x430 */
    int joint[4];           /* 0x434 */
    unsigned char isNet;    /* 0x444 */
    unsigned char unk445;
    unsigned char unk446;
    static void *operator new(unsigned size) { return FUN_00000bcc(size); }
};

/* The collision model of a prop. */
struct GroundPropShadow {
    int number;             /* 0x00 */
    unsigned char loaded;   /* 0x04 */
    Motion motion;          /* 0x08 */
    MovingModel *model;     /* 0x18 */
    unsigned char loaded2, loaded3, loaded4;    /* 0x1c */
    Motion motion2, motion3, motion4;           /* 0x20 */
    int unk50;
    static void *operator new(unsigned size) { return FUN_00000bcc(size); }
};

/* A place where an effect runs. */
struct EffectPlace {
    Mat4 place;
    int effect;
};

struct Bounds {
    Vec4 center;
    float radius;
};

/* A point of the ground, read from a file of groups of points. */
struct GroundPoint {
    float x, y, z, w;                           /* 0x00 */
    int id;                                     /* 0x10 */
    int unk14[3];
};

/* A stand of the gallery. */
struct GroundSeat {
    int id;                                     /* 0x00 */
    char pad04[0xc];
    Vec4 pos;                                   /* 0x10 middle of the stand */
    Vec4 extent;                                /* 0x20 */
};

enum { GROUND_LAYERS = 6, PLAYER_PLACES = 16 };

struct Ground {
    void *vtable;                               /* 0x000 */
    ModelActor *sky;                            /* 0x004 */
    int unk008;
    void *light;                                /* 0x00c */
    Vector<ModelFile *> models;                 /* 0x010 */
    Vector<ModelFile *> collisions;             /* 0x01c */
    Vector<ModelActor *> gallery;               /* 0x028 */
    Vector<TextureMotion *> galleryTextures;    /* 0x034 */
    Vector<ModelMotor *> layers[GROUND_LAYERS]; /* 0x040 */
    Vector<Bounds> bounds[GROUND_LAYERS];       /* 0x088 */
    Vector<ModelMotor *> layerCollisions[GROUND_LAYERS]; /* 0x0d0 */
    Vector<GroundProp *> propCollisions;        /* 0x118 */
    Vector<GroundProp *> scenery;               /* 0x124 */
    Vector<GroundProp *> sceneryCollisions;     /* 0x130 */
    Vector<GroundProp *> people;                /* 0x13c */
    Vector<GroundProp *> props;                 /* 0x148 */
    Vector<GroundPropShadow *> propShadows;     /* 0x154 */
    char pad160[0x350 - 0x160];
    Mat4 umpirePlace;                           /* 0x350 */
    Mat4 places[PLAYER_PLACES];                 /* 0x390 */
    unsigned char hasPlace[PLAYER_PLACES];      /* 0x790 */
    unsigned char hasUmpire;                    /* 0x7a0 */
    Vector<EffectPlace> effects;                /* 0x7a4 */
    Vector<Vec4> lamps;                         /* 0x7b0 */
    Vector<Vector<GroundPoint *> > pointGroups; /* 0x7bc */
    char pointPath[0x100];                      /* 0x7c8 the file they come from */
    char pad8c8[0x8e0 - 0x8c8];
    Vector<GroundSeat> seats;                   /* 0x8e0 */
    char pad8ec[0xd20 - 0x8ec];
    int umpireChair;                            /* 0xd20 */
    int row;                                    /* 0xd24 */
    char dir[0x40];                             /* 0xd28 */
    char base[0x88];                            /* 0xd68 */
};

#endif
