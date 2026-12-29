/* A flying ball (0x1e0 bytes) and the game's ball that records the path of a flight, as the start functions
   (0x8f948, 0x8fcd8) use them. They step a copy of the ball ahead. Names provisional. */
#ifndef HST_BALL_FLIGHT_H
#define HST_BALL_FLIGHT_H

/* A copy of Vec4 made directly is expanded in place. In the generated copy constructor of BallFlight the copies are
   calls of the one the compiler emits (0x4c644), as inlining from the innermost function outwards leaves them. */
#pragma inline_bottom_up on

struct PlainVec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Vec4 {
    float x, y, z, w;
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct BallMatrix {
    float m[16];
    BallMatrix(const BallMatrix &o);    /* 0x58694 */
} __attribute__((aligned(16)));

struct BallKind {
    int value;
    BallKind(const BallKind &o);        /* 0x8fcc8 */
};

struct BallSpin {
    float f[36];
    BallSpin(const BallSpin &o);        /* 0x8fbc8 */
} __attribute__((aligned(16)));

class BallFlight {
public:
    virtual void key();                 /* keeps the vtable out of the units that include this */
    virtual ~BallFlight();              /* 0xc24a8 */
    int state;                          /* 0x004 */
    Vec4 position;                /* 0x010 */
    Vec4 velocity;
    Vec4 unk30, unk40;
    BallMatrix unk50, unk90, unkd0;
    float unk110, unk114, unk118, unk11c, unk120, unk124, unk128, unk12c, unk130;
    BallKind kind;                      /* 0x134 */
    BallSpin spin;                      /* 0x140 */
    unsigned char unk1d0;
    int bounces;                        /* 0x1d4 */
};

/* Allocator tag of the list calls. */
struct PathTag {};

/* One list of the recorded path: positions or bounces. */
struct PathList {
    void *data;
    int size;
    int capacity;
};

struct GameBall {
    BallFlight flight;                  /* 0x000 */
    char pad1e0[0x264 - 0x1e0];
    int unk264;
    int unk268;
    PathList positions;                 /* 0x26c */
    PathList bounces;                   /* 0x278 */
    unsigned char unk284;
    int unk288;
    char pad28c[4];
    char sound;                         /* 0x290 */
};

#endif
