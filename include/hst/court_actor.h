/* Court onlookers (fisherman, ninja, snowman ...) and what their update touches. */
#ifndef HST_COURT_ACTOR_H
#define HST_COURT_ACTOR_H

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Mat4 &m) : r0(m.r0), r1(m.r1), r2(m.r2), r3(m.r3) {}
};

/* Vector and triangle of the collision record, copied by functions of their own. */
struct HitVec4 {
    float x, y, z, w;
    HitVec4(const HitVec4 &);
} __attribute__((aligned(16)));

struct TriKey {
    HitVec4 a, b, c;
    int type, id;
    TriKey(const TriKey &);
};

struct ModelResource {
    char pad00[8];
    float length;           /* 0x08 */
};

/* One motion track of a model. */
struct Track {
    ModelResource **motion; /* 0x00 */
    char pad04[0x10 - 4];
    float frame;            /* 0x10 */
    float time;             /* 0x14 */
    float speed;            /* 0x18 */
    char pad1c[0x34 - 0x1c];
};

struct ActorModel {
    char pad000[0x30];
    Mat4 place;             /* 0x030 */
    char pad070[0x80 - 0x70];
    float shownFrame;       /* 0x080 */
    char pad084[0xc0 - 0x84];
    unsigned char loop;     /* 0x0c0 */
    float speed;            /* 0x0c4 */
    char pad0c8[0xd0 - 0xc8];
    float speedBefore;      /* 0x0d0 */
    char pad0d4[0xf4 - 0xd4];
    Track track[1];         /* 0x0f4 */
    char pad128[0x158 - 0x128];
    int firstTrack;         /* 0x158 */
    int lastTrack;          /* 0x15c */
    char pad160[0x1b0 - 0x160];
    int LastTrack() const { return lastTrack; }
    bool IsDone() const;
};

inline bool ActorModel::IsDone() const
{
    for (int i = firstTrack; i <= LastTrack(); i++)
        if (track[i].frame < (track[i].motion != 0 ? (*track[i].motion)->length : 0.0f))
            return false;
    return true;
}

/* States */
enum { ACTOR_START, ACTOR_IDLE, ACTOR_KNOCKED, ACTOR_ACT, ACTOR_GONE, ACTOR_LEAVE };

struct CourtActor {
    char pad000[0x3c];
    int state;              /* 0x03c ACTOR_ */
    Vec4 pos;               /* 0x040 */
    char pad050[0xa0 - 0x50];
    Mat4 place;             /* 0x0a0 */
    ActorModel idle;        /* 0x0e0 */
    ActorModel act;         /* 0x290 */
    char pad440[4];
    ActorModel *shape;      /* 0x444 what the ball collides with */
    char pad448[0x454 - 0x448];
    int kind;               /* 0x454 */
    int index;              /* 0x458 into the tables per actor */
    int time;               /* 0x45c */
    int pad460;
    unsigned char changed;  /* 0x464 */
    unsigned char visible;  /* 0x465 */
    char pad466;
    unsigned char held;     /* 0x467 */
    char pad468[8];
    Vec4 vel;               /* 0x470 */
    int id;                 /* 0x480 */
    unsigned char placeProp; /* 0x484 */
    char pad485[0x490 - 0x485];
    Vec4 propDir;           /* 0x490 */
    Vec4 propPos;           /* 0x4a0 */
    unsigned char propOn;   /* 0x4b0 */
    int propTime;           /* 0x4b4 */
    char pad4b8[4];
    unsigned char late;     /* 0x4bc */
    unsigned char always;   /* 0x4bd */
    char pad4be[0x4cc - 0x4be];
    int joint[5];           /* 0x4cc */
    int hits;               /* 0x4e0 */
    int frame;              /* 0x4e4 */
    unsigned char done;     /* 0x4e8 */
    char pad4e9[0x4f0 - 0x4e9];
    int points;             /* 0x4f0 */
    void SetState(int newState)
    {
        if (state != newState) {
            state = newState;
            changed = 1;
        }
    }
    void Hide();
};

/* What the ball hit last. */
struct Hit {
    HitVec4 v0, v1, v2;     /* 0x00 */
    float unk30, unk34;     /* 0x30 */
    int unk38, unk3c;       /* 0x38 */
    ActorModel *model;      /* 0x40 */
    TriKey triangle;        /* 0x50 */
};

struct Court {
    char pad000[0x20];
    Vec4 ballVel;           /* 0x020 */
    char pad030[0x140 - 0x30];
    Hit hit;                /* 0x140 */
    char pad1d0[0x2f0 - 0x1d0];
    Vec4 ballPos;           /* 0x2f0 */
    Vec4 BallVel() const { return ballVel; }
};

struct Match {
    char pad00[0x58];
    int serve;              /* 0x58 */
};

struct Effects {
    char pad00[0x44];
    int particles;          /* 0x44 */
};

struct Game {
    char pad00[0x3c];
    int mode;               /* 0x3c */
    char pad40[0x88 - 0x40];
    Court *court;           /* 0x88 */
    char pad8c[0x90 - 0x8c];
    Effects *effects;       /* 0x90 */
    char pad94[0x9c - 0x94];
    Match *match;           /* 0x9c */
};

struct Camera {
    char pad000[0x1d0];
    Vec4 eye;               /* 0x1d0 */
};

struct Random {
    char pad0000[0x1360];
    unsigned seed;          /* 0x1360 */
};

#endif
