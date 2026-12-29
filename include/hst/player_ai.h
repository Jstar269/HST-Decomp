/* The computer player (PlayerAI.cpp): the player object, its odds, the ball it follows and the rules of the match. */
#ifndef HST_PLAYER_AI_H
#define HST_PLAYER_AI_H

#ifdef __cplusplus

#include "hst/pad_state.h"

/* The source defines Vec4Add, Vec4Sub and Vec4Mul as the vector functions of its module before the include. */
struct Vec4;
extern "C" {
void Vec4Add(Vec4 *out, const Vec4 *a, const Vec4 *b);
void Vec4Sub(Vec4 *out, const Vec4 *a, const Vec4 *b);
void Vec4Mul(Vec4 *out, const Vec4 *a, const Vec4 *b);
}

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    Vec4 operator-(const Vec4 &b) const
    {
        Vec4 r;
        Vec4Sub(&r, this, &b);
        return r;
    }
    Vec4 &operator+=(const Vec4 &b)
    {
        Vec4Add(this, this, &b);
        return *this;
    }
    Vec4 &operator*=(const Vec4 &b)
    {
        Vec4Mul(this, this, &b);
        return *this;
    }
} __attribute__((aligned(16)));

static inline Vec4 operator*(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    Vec4Mul(&r, &a, &b);
    return r;
}

/* Odds of one serve (first or second). */
struct ServeParam {
    float kind[3];          /* 0x00 weights of the three buttons */
    float stand[3];         /* 0x0c weights of the places to stand */
    float curve[3];         /* 0x18 weights of straight, inward and outward */
    float unk24;
    float power;            /* 0x28 */
    float late;             /* 0x2c percent chance to hit on the way down */
};

/* Odds of doubles, of the run at the serve and of the choice of a shot. */
struct PairParam {
    signed char serveDash;  /* 0x00 percent chance to run forward at the serve */
    char pad01[0x20 - 1];
    float place;            /* 0x20 weight of the shots that the table names for the places of the players */
    float own;              /* 0x24 weight of a shot of the player's own choice */
    float outWait;          /* 0x28 wait after a hit outside the court */
    float inWait;           /* 0x2c */
    char pad30[4];
    float slice;            /* 0x34 */
    float help;             /* 0x38 */
    signed char shot[3];    /* 0x3c weights of the player's own choice: kind, depth and side */
    signed char depth[3];   /* 0x3f */
    signed char side[3];    /* 0x42 */
    char pad45[0x48 - 0x45];
};

/* Odds of the computer player; the base row and the row of the player are added. */
struct AIParam {
    char pad000[0x50];
    float smash;            /* 0x050 percent chance to go for a smash */
    int foreFrames;         /* 0x054 thirtieths of a second needed to change to the forehand */
    char pad058[0x60 - 0x58];
    short place[9];         /* 0x060 weights of the ways to choose the place of the hit */
    char pad072[0x84 - 0x72];
    float outBall;          /* 0x084 percent chance to see that the ball goes out */
    int giveUp;             /* 0x088 one when the player stops at once on a lost ball */
    char pad08c[0x94 - 0x8c];
    int unk94;              /* 0x094 */
    char pad098[0xa4 - 0x98];
    float overLine;         /* 0x0a4 percent chance to aim at the side line itself */
    short marginFar;        /* 0x0a8 centimetres kept from the side line */
    short marginNear;       /* 0x0aa the same from inside the court */
    char pad0ac[0xbc - 0xac];
    signed char lobAgain;   /* 0x0bc percent chances of the kinds of return in singles */
    signed char slice;      /* 0x0bd */
    signed char wide;       /* 0x0be */
    signed char lowBall;    /* 0x0bf */
    signed char farBall;    /* 0x0c0 */
    signed char curve;      /* 0x0c1 */
    signed char behind;     /* 0x0c2 */
    signed char lob;        /* 0x0c3 */
    char pad0c4[0x11c - 0xc4];
    float outWait;          /* 0x11c wait after a hit outside the court */
    float inWait;           /* 0x120 */
    char pad124[4];
    float walk;             /* 0x128 */
    char pad12c[0x158 - 0x12c];
    signed char learn;      /* 0x158 */
    char pad159[0x160 - 0x159];
    ServeParam serve[2];    /* 0x160 */
    char pad1c0[0x1d4 - 0x1c0];
    float receiveX;         /* 0x1d4 centimetres */
    float receiveZ1;        /* 0x1d8 first serve */
    float receiveStep1;     /* 0x1dc */
    float receiveZ2;        /* 0x1e0 second serve */
    float receiveStep2;     /* 0x1e4 */
    PairParam pair;         /* 0x1e8 */
};

struct Motion {
    char pad000[0xf0];
    int id;                 /* 0x0f0 */
    char pad0f4[0x108 - 0xf4];
    float frame;            /* 0x108 */
};

struct Model {
    char pad00[0x58];
    Motion *motion;         /* 0x58 */
    int MotionId() const { return motion ? motion->id : -1; }
    float MotionFrame() const { return motion ? motion->frame : 0.0f; }
};

struct PlayerAI {
    char pad000[0x3c];
    int motion;             /* 0x03c */
    int step;               /* 0x040 */
    char pad044[0x144 - 0x44];
    int side;               /* 0x144 */
    int number;             /* 0x148 */
    char pad14c[0x150 - 0x14c];
    int leftHanded;         /* 0x150 */
    struct Racket *racket;  /* 0x154 */
    char pad158[0x408 - 0x158];
    unsigned char active;   /* 0x408 */
    char pad409[0x414 - 0x409];
    int kind;               /* 0x414 */
    unsigned char unk418;
    unsigned char swinging; /* 0x419 */
    char pad41a[0x440 - 0x41a];
    int swingLevel;         /* 0x440 */
    int swingKind;          /* 0x444 */
    char pad448[0x580 - 0x448];
    Vec4 pos;               /* 0x580 */
    Vec4 oldPos;            /* 0x590 */
    Vec4 dir;               /* 0x5a0 */
    char pad5b0[0x5bc - 0x5b0];
    Model *model;           /* 0x5bc */
    char pad5c0[0x7f0 - 0x5c0];
    int state;              /* 0x7f0 */
    int pairSide;           /* 0x7f4 */
    int timer;              /* 0x7f8 */
    unsigned char unk7fc;
    int voice;              /* 0x800 */
    unsigned char unk804;
    unsigned char late;     /* 0x805 */
    float timing;           /* 0x808 height of the ball at the hit */
    float standX;           /* 0x80c */
    Vec4 stick;             /* 0x810 */
    int unk820;
    int unk824;
    int lastSide;           /* 0x828 side of the last hit */
    int numServe[2][3];     /* 0x82c serves of the opponent: first or second, place */
    int crossShots;         /* 0x844 */
    int straightShots;      /* 0x848 */
    int unk84c;
    int unk850;
    int unk854;
    int unk858;
    int judgeRally;         /* 0x85c */
    float judgeRate;        /* 0x860 */
    int judgeWait;          /* 0x864 */
    unsigned char unk868;
    unsigned char walking;  /* 0x869 */
    unsigned char unk86a;
    unsigned char unk86b;
    unsigned char unk86c;
    float habit;            /* 0x870 -1 to 1 */
    char pad874[0x880 - 0x874];
    Vec4 target;            /* 0x880 */
    Vec4 approach;          /* 0x890 a second's way; w is the time it takes */
    unsigned char placed;   /* 0x8a0 a place for the hit was looked for */
    unsigned char noPlace;  /* 0x8a1 no way to choose it worked */
    unsigned char tooLow;   /* 0x8a2 */
    unsigned char inRange;  /* 0x8a3 */
    unsigned char strong;   /* 0x8a4 */
    unsigned char smash;    /* 0x8a5 */
    char pad8a6[2];
    int unk8a8[3];
    int unk8b4[3];
    unsigned char unk8c0;
    int plan;               /* 0x8c4 */
    int unk8c8;
    int unk8cc;
    int unk8d0;
    int swingWait;          /* 0x8d4 */
    unsigned char forehand; /* 0x8d8 */
    int nextShot;           /* 0x8dc */
    int shot;               /* 0x8e0 SHOT_ */
    char pad8e4[0x8f0 - 0x8e4];
    Vec4 aim;               /* 0x8f0 w is the best distance so far */

    Vec4 Dir() const { return dir; }
    float HandSign() const { return leftHanded == 0 ? 1.0f : -1.0f; }
    /* Whether a ball at distance `dx` is on the forehand side. */
    bool IsForehand(float dx) const { return dx * HandSign() >= 0.0f; }
};

/* Match rules. */
struct Rules {
    char pad00[0x45];
    unsigned char singles;  /* 0x45 */
    char pad46[0x50 - 0x46];
    int server;             /* 0x50 */
    char pad54[4];
    int serveSide;          /* 0x58 1 or -1 */
    unsigned char unk5c;
    char pad5d[0x61 - 0x5d];
    unsigned char unk61;
    char pad62[0x8c - 0x62];
    int serveNo;            /* 0x8c first or second serve */
    int rally;              /* 0x90 */
    char pad94[0x9c - 0x94];
    int lostSide;           /* 0x9c */
    char pada0[0xac - 0xa0];
    int unkac;
    bool IsSingles() const { return singles; }
    bool IsDoubles() const { return !IsSingles(); }
};

/* What the ball does at a point of its path (the states of Body in body_step_000c2aa0.cpp). */
enum PathState { PATH_FLYING, PATH_BOUNCED, PATH_SLIDING, PATH_RESTING };

/* One point of the path of the ball. */
struct PathPoint {
    int frame;
    unsigned char inPlay;   /* 0x04 inside the court */
    PathState state;        /* 0x08 */
    Vec4 pos;               /* 0x10 */
};

struct Path {
    PathPoint *data;
    unsigned count;
    unsigned capacity;
    int Size() const { return count; }
    const PathPoint &At(unsigned i) const
    {
        if (i >= count)
            i = count - 1;
        return data[i];
    }
};

struct BallTrack {
    Path path;
    Path bounces;           /* 0x0c */
};

struct Ball {
    char pad000[0x10];
    Vec4 pos;               /* 0x010 */
    Vec4 speed;             /* 0x020 */
    char pad030[0x110 - 0x30];
    float unk110;           /* 0x110 */
    char pad114[0x1d4 - 0x114];
    int unk1d4;
    char pad1d8[0x22c - 0x1d8];
    int state;              /* 0x22c */
    int side;               /* 0x230 side that hit it last */
    int hitter;             /* 0x234 index of the player that hit it last, or below zero */
    int unk238;
    int unk23c;
    char pad240[0x268 - 0x240];
    int frame;              /* 0x268 */
    BallTrack track;        /* 0x26c */
    unsigned char dead;     /* 0x284 */
    Vec4 Pos() const { return pos; }
};

struct PlayerList {
    PlayerAI *list[4];
    PlayerAI *const &operator[](int i) const { return list[i]; }
};

struct Game {
    char pad00[0x70];
    PlayerList player;      /* 0x70 */
    char pad80[8];
    Ball *ball;             /* 0x88 */
};

/* Pad that the computer player fills in: the same record that the game reads the buttons of a human into (Pad in
   pad_use_idle_0001ebd4.cpp, StepInput in step_input.h). A button that has just been pressed holds zero. */
struct AiPad {
    bool enabled;           /* 0x00 */
    int delay;              /* 0x04 */
    unsigned char unk08;
    int unk0c;
    int unk40[16] __attribute__((aligned(64)));     /* 0x40 */
    unsigned held;          /* 0x80 */
    unsigned ignored;       /* 0x84 */
    PadBits byte88;         /* 0x88 */
    PadBits byte89;         /* 0x89 */
    PadBits byte8a;         /* 0x8a */
    PadBits byte8b;         /* 0x8b */
    PadBits byte8c;         /* 0x8c */
    PadBits byte8d;         /* 0x8d */
    float stickX;           /* 0x90 */
    float stickY;           /* 0x94 */
    float stick2X;          /* 0x98 */
    float stick2Y;          /* 0x9c */
    Vec4 stick;             /* 0xa0 direction of the stick on the court */
    Vec4 stick2;            /* 0xb0 */
    AiPad();
    ~AiPad();
};

#endif /* __cplusplus */

#endif
