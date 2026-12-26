/* The umpire on the chair, the ball contact it reacts to and the objects it reads. Field names are a guess from the sources that use them. */
#ifndef HST_UMPIRE_H
#define HST_UMPIRE_H

/* The point type is named after its copy constructor, whose address differs between the modules. */
#ifndef UMPIRE_POINT
#define UMPIRE_POINT C_0004c644
#endif

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Mat4 &o) : r0(o.r0), r1(o.r1), r2(o.r2), r3(o.r3) {}
};

/* Point with an out-of-line copy constructor. */
struct UMPIRE_POINT {
    float x, y, z, w;
    UMPIRE_POINT(const UMPIRE_POINT &o);
} __attribute__((aligned(16)));

/* Triangle a ball touched. */
struct TriKey {
    Vec4 v[3];
    int type;
    int id;
    TriKey(const TriKey &o);
};

/* Last contact of the ball. */
struct Contact {
    UMPIRE_POINT at;                      /* 0x00 */
    UMPIRE_POINT normal;                  /* 0x10 */
    UMPIRE_POINT speed;                   /* 0x20 */
    float unk30;
    float unk34;
    int unk38;
    int unk3c;
    int object;                         /* 0x40 */
    TriKey triangle;                /* 0x50 */
};

struct MotionData {
    char pad0[8];
    float length;                       /* 0x08 */
};

struct Track {
    int motion;                         /* 0x00 */
    MotionData **data;                  /* 0x04 */
    char pad08[0x14 - 0x08];
    float time;                         /* 0x14 */
    char pad18[4];
    float rate;                         /* 0x1c */
    char pad20[0x34 - 0x20];
};

struct Obj {
    char pad000[0xc0];
    char loop;                          /* 0xc0 */
    float speed;                        /* 0xc4 */
    char padc8[8];
    float rate;                         /* 0xd0 */
    char padd4[0xf0 - 0xd4];
    Track track[2];                     /* 0xf0 */
    int first;                          /* 0x158 */
    int last;                           /* 0x15c */

    int Last() const { return last; }
    bool IsRunning(int i) const { return track[i].time < Length(i); }
    float Length(int i) const { return track[i].data != 0 ? (*track[i].data)->length : 0.0f; }
    int IsDone() const
    {
        for (int i = first; i <= Last(); i++) {
            if (IsRunning(i))
                return 0;
        }
        return 1;
    }
    int AnyActive() const
    {
        for (int i = first; i <= Last(); i++) {
            if (track[i].rate != 0.0f)
                return 1;
        }
        return 0;
    }
};

enum UmpireState { UMPIRE_START, UMPIRE_READY, UMPIRE_IDLE, UMPIRE_WATCH, UMPIRE_RALLY, UMPIRE_CALL, UMPIRE_HIT, UMPIRE_END };

struct Umpire {
    char pad00[0x3c];
    Obj *model;                         /* 0x3c */
    int object;                         /* 0x40 id of the chair among the things a ball can touch */
    char pad44[0x50 - 0x44];
    Mat4 mat;                           /* 0x50 */
    char pad90[0xc0 - 0x90];
    int state;                          /* 0xc0 */
    unsigned char changed;              /* 0xc4 */
    int frame;                          /* 0xc8 */
    char padcc;
    unsigned char hold;                 /* 0xcd */
};

struct Rally {
    char pad000[0x144];
    int turn;                           /* 0x144 */
};

struct Ball {
    char pad000[0x140];
    Contact contact;                    /* 0x140 */
    char pad1d0[0x2f0 - 0x1d0];
    Vec4 pos;                           /* 0x2f0 */
    Vec4 Pos() const { return pos; }
};

struct Effects {
    char pad00[0x44];
    void *owner;                        /* 0x44 */
};

/* Owner of the replays; only the flag used here. */
struct Replay {
    char pad000[0x521];
    unsigned char playing;              /* 0x521 */
};

struct Game {
    char pad00[0x88];
    Ball *ball;                         /* 0x88 */
    char pad8c[4];
    Effects *effects;                   /* 0x90 */
    char pad94[0xa0 - 0x94];
    Replay *replay;                     /* 0xa0 */
};

struct Rule {
    char pad00[0x5d];
    unsigned char unk5d;
    char pad5e[0xa0 - 0x5e];
    int winner;                         /* 0xa0 */
};

static inline void SetState(Umpire *self, int state)
{
    if (self->state != state) {
        self->state = state;
        self->changed = 1;
    }
}

#endif
