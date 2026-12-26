/* The mark drawn at the ball when it is served, hit or bounces, and the effect object that plays on it.
   Written from the accesses; names provisional. */
#ifndef HST_BOUNCE_MARK_H
#define HST_BOUNCE_MARK_H

/* A source that needs the vector operators defines MARK_VEC_ADD, MARK_VEC_SUB, MARK_VEC_SCALE and MARK_VEC_NORMAL as the
   functions of its module before it includes this file. */
struct MarkVec4;
#ifdef MARK_VEC_ADD
extern "C" {
void MARK_VEC_ADD(MarkVec4 *, const MarkVec4 *, const MarkVec4 *);
void MARK_VEC_SUB(MarkVec4 *, const MarkVec4 *, const MarkVec4 *);
void MARK_VEC_SCALE(MarkVec4 *, const MarkVec4 *, float);
void MARK_VEC_NORMAL(MarkVec4 *, const MarkVec4 *);
}
#endif

/* The operators are members: free functions give the temporaries other stack slots. */
struct MarkVec4 {
    float x, y, z, w;
    MarkVec4() {}
    MarkVec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
#ifdef MARK_VEC_ADD
    MarkVec4 operator+(const MarkVec4 &b) const { MarkVec4 r; MARK_VEC_ADD(&r, this, &b); return r; }
    MarkVec4 operator-(const MarkVec4 &b) const { MarkVec4 r; MARK_VEC_SUB(&r, this, &b); return r; }
    MarkVec4 operator*(float s) const { MarkVec4 r; MARK_VEC_SCALE(&r, this, s); return r; }
    MarkVec4 Normal() const { MarkVec4 r; MARK_VEC_NORMAL(&r, this); r.w = 0.0f; return r; }
#endif
} __attribute__((aligned(16)));

struct MarkMat4 {
    MarkVec4 r0, r1, r2, r3;
};

struct MarkAnimData { char pad0[8]; float length; };
struct MarkAnim { MarkAnimData *data; };

/* One animation track of the effect object (0x34 bytes). */
struct MarkTrack {
    int unk0;
    MarkAnim *anim;         /* 0x04 */
    char pad08[0x14 - 8];
    float time;             /* 0x14 */
    char pad18[0x1c - 0x18];
    float step;             /* 0x1c, zero while the track is still */
    char pad20[0x34 - 0x20];
};

/* An animated model (its other methods are plain functions). */
struct B_00056b98 {
    B_00056b98();
    virtual ~B_00056b98();
    virtual void v1();
    virtual void Load(const char *file, const char *dir, int, int, int, int);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool IsFinished();   /* vtable offset 0x24 */
    char pad004[0xc0 - 4];
    unsigned char unkc0;    /* 0xc0 */
    char padc1[3];
    float speed;            /* 0xc4 */
    char pad0c8[0xd0 - 0xc8];
    float step;             /* 0xd0 */
    char pad0d4[0xf0 - 0xd4];
    MarkTrack track[2];     /* 0xf0 */
    int first;              /* 0x158 */
    int last;               /* 0x15c */
    char pad160[0x1b0 - 0x160];

    int Last() const { return last; }
    bool IsPlaying()
    {
        for (int i = first; i <= Last(); i++) {
            if (track[i].step != 0.0f)
                return true;
        }
        return false;
    }
    bool IsAtEnd()
    {
        for (int i = first; i <= Last(); i++) {
            MarkAnim *a = track[i].anim;
            float length = a ? a->data->length : 0.0f;
            if (track[i].time < length)
                return false;
        }
        return true;
    }
};

/* The effect object of the bounce mark. The number in the name is the destructor's address. */
#ifndef MARK_EFFECT_CLASS
#define MARK_EFFECT_CLASS C_000ced88
#endif
struct MARK_EFFECT_CLASS : B_00056b98 {
    MARK_EFFECT_CLASS(const char *name);
    virtual ~MARK_EFFECT_CLASS();
    int delay;              /* 0x1b0 */
    char pad1b4[0x1c0 - 0x1b4];
};
typedef MARK_EFFECT_CLASS MarkEffect;

#define MARK_EFFECT_COUNT 22

/* Base class of the drawn objects, with an out-of-line constructor. */
struct B_0001f06c {
    B_0001f06c();
    virtual ~B_0001f06c();
    char pad04[0x3c - 4];
};

#ifndef BOUNCE_MARK_CLASS
#define BOUNCE_MARK_CLASS C_000cede4    /* the class is named after its constructor's address */
#endif
struct BOUNCE_MARK_CLASS : B_0001f06c {
    BOUNCE_MARK_CLASS(int id);
    virtual ~BOUNCE_MARK_CLASS();
    MarkEffect *current;                    /* 0x3c, the effect that plays now */
    MarkEffect *effect[MARK_EFFECT_COUNT];  /* 0x40 */
    int unk98;
    B_00056b98 *extra;                      /* 0x9c, second effect on one stage */
    MarkVec4 pos;                           /* 0xa0 */
    unsigned char extraOn;                  /* 0xb0 */
    unsigned char served;                   /* 0xb1 */
    char padb2[2];
    int color;                              /* 0xb4 */
    float alpha;                            /* 0xb8 */
};
typedef BOUNCE_MARK_CLASS BounceMark;

/* The ball's model: its matrix (r3 is the position) and size. */
struct MarkBody {
    char pad00[0x30];
    MarkMat4 place;         /* 0x30 */
    char pad70[0x84 - 0x70];
    float size;             /* 0x84 */
};

struct MarkBall {
    int unk00;
    int kind;               /* 0x004 */
    char pad008[0x20 - 8];
    MarkVec4 speed;         /* 0x020 */
    char pad030[0x1d4 - 0x30];
    int bounces;            /* 0x1d4 */
    char pad1d8[0x22c - 0x1d8];
    int state;              /* 0x22c */
    char pad230[0x284 - 0x230];
    unsigned char inPlay;   /* 0x284 */
    char pad285[0x290 - 0x285];
    MarkBody body;          /* 0x290 */
    MarkVec4 GetSpeed() const { return speed; }
};

struct MarkPlayer {
    char pad000[0x3c];
    int state;              /* 0x03c */
    char pad040[0x400 - 0x40];
    unsigned char active;   /* 0x400 */
};

struct MarkRally {
    char pad00[0x58];
    int needed;             /* 0x58 */
};

struct MarkEffectKind { int unk0, kind, unk8, unkc; };

struct MarkEffects {
    char pad00[0x44];
    void *particles;        /* 0x44 */
    int unk48;
    void *quads;            /* 0x4c */
    char pad50[0x60 - 0x50];
    MarkVec4 pos;           /* 0x60 */
    char pad70[0x80 - 0x70];
    int player;             /* 0x80 */
    MarkEffectKind kind[1]; /* 0x84 */
    MarkVec4 GetPos() const { return pos; }
};

struct MarkGame {
    char pad00[0x3c];
    int mode;               /* 0x3c */
    char pad40[0x70 - 0x40];
    MarkPlayer *player[6];  /* 0x70 */
    MarkBall *ball;         /* 0x88 */
    int unk8c;
    MarkEffects *effects;   /* 0x90 */
    char pad94[0x9c - 0x94];
    MarkRally *rally;       /* 0x9c */
};

struct MarkRule {
    char pad00[0x5e];
    unsigned char unk5e;
    unsigned char unk5f;
    char pad60[0x84 - 0x60];
    unsigned char unk84;
};

struct MarkStage {
    char pad0000[0x1364];
    int id;                     /* 0x1364 */
    char pad1368[0x14b8 - 0x1368];
    unsigned char extraShown;   /* 0x14b8 */
};

#endif
