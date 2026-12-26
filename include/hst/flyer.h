/* Court passers-by (runner, swallow, wolf, dolphin, jet ...) and what their update touches. C++ only. */
#ifndef HST_FLYER_H
#define HST_FLYER_H

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Vec4 &a, const Vec4 &b, const Vec4 &c, const Vec4 &d);
    Mat4(const Mat4 &m) : r0(m.r0), r1(m.r1), r2(m.r2), r3(m.r3) {}
};

enum { FLYER_WAIT = 1, FLYER_RUN = 2 };

/* Kinds, named after the sound each one plays. */
enum {
    FLYER_0, FLYER_DOLPHIN, FLYER_WOLF, FLYER_3, FLYER_RUNNER, FLYER_FLYING, FLYER_6, FLYER_7, FLYER_SWALLOW, FLYER_9,
    FLYER_10, FLYER_CREATURE, FLYER_JET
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
    char pad14[0x34 - 0x14];
};

struct FlyerModel {
    char pad000[0x30];
    Mat4 place;             /* 0x030 */
    char pad070[0xc0 - 0x70];
    unsigned char loop;     /* 0x0c0 */
    float speed;            /* 0x0c4 */
    char pad0c8[0xd0 - 0xc8];
    float speedBefore;      /* 0x0d0 */
    char pad0d4[0xf4 - 0xd4];
    Track track[1];         /* 0x0f4 */
    char pad128[0x158 - 0x128];
    int firstTrack;         /* 0x158 */
    volatile int lastTrack; /* 0x15c */
    Mat4 *pose;             /* 0x160 */
    char pad164[0x1b0 - 0x164];
    bool IsDone() const;
    void SetPose(int bone, Mat4 m) { pose[bone] = m; }
};

inline bool FlyerModel::IsDone() const
{
    for (int i = firstTrack; i <= lastTrack; i++)
        if (track[i].frame < (track[i].motion != 0 ? (*track[i].motion)->length : 0.0f))
            return false;
    return true;
}

struct Flyer {
    char pad000[0x3c];
    int state;              /* 0x03c FLYER_ */
    char pad040[0x50 - 0x40];
    FlyerModel model;       /* 0x050 */
    int lastServe;          /* 0x200 */
    char pad204[4];
    int lastRally;          /* 0x208 */
    int kind;               /* 0x20c */
    Vec4 from;              /* 0x210 */
    Vec4 to;                /* 0x220 */
    Vec4 pos;               /* 0x230 */
    int waited;             /* 0x240 */
    int frame;              /* 0x244 */
    unsigned char changed;  /* 0x248 */
    char pad249[0x258 - 0x249];
    int bone[3];            /* 0x258 */
    int sound;              /* 0x264 */
    unsigned char asked;    /* 0x268 */
    char pad269[3];
    int poseA;              /* 0x26c */
    int poseB;              /* 0x270 */
    void SetState(int newState)
    {
        if (state != newState) {
            state = newState;
            changed = 1;
        }
    }
};

struct Court {
    char pad000[0x22c];
    int phase;              /* 0x22c */
    char pad230[4];
    int server;             /* 0x234 */
    char pad238[0x2f4 - 0x238];
    float ballY;            /* 0x2f4 */
};

struct Match {
    char pad00[0x58];
    int serve;              /* 0x58 */
};

struct Player {
    char pad000[0x4e8];
    int unk4e8;             /* 0x4e8 */
};

struct Game {
    char pad00[0x3c];
    int mode;               /* 0x3c */
    char pad40[0x70 - 0x40];
    Player *player[6];      /* 0x70 */
    Court *court;           /* 0x88 */
    char pad8c[0x9c - 0x8c];
    Match *match;           /* 0x9c */
};

struct Random {
    char pad0000[0x1360];
    unsigned seed;          /* 0x1360 */
};

/* Hermite curve: its basis times the two ends and their tangents. */
struct Curve {
    Mat4 coefficients;
    const Mat4 *basis;
    Curve();
    void Set(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end);
    void SetEnds(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end);
    void SetRows(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end);
    void SetMore(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end);
    void Eval(Vec4 *out, float t) const;
};

#endif
