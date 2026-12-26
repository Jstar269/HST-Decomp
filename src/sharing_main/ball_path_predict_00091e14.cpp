/* HSTMATCH module=hstp_trans_main.prx start=0x00091e14 end=0x000920b8 symbol=FUN_00091e14 lang=c++ */
/* Clone of src/eboot/ball_path_predict_00090214.cpp: addresses substituted, assertions of this module added by an AI agent; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane fm7); exact match verified; names and types await human review. */
/* Steps a copy of the ball ahead and records each position until the second bounce; a record also says whether the
   point is inside the court limits. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));
struct Mat4 { float m[16]; } __attribute__((aligned(16)));
struct Spin { float f[36]; } __attribute__((aligned(16)));
struct Kind { int value; };

/* state of a flying ball: copied into a local object that is stepped ahead */
struct Ball {
    void *vtable;
    int state;              /* 0x004 */
    int pad08[2];
    Vec4 position;          /* 0x010 */
    Vec4 velocity;
    Vec4 v30, v40;
    Mat4 m50, m90, md0;
    float values[9];        /* 0x110 */
    Kind kind;              /* 0x134 */
    Spin spin;              /* 0x140 */
    unsigned char f1d0;
    int bounces;            /* 0x1d4 */
};
struct Point {
    float x, z;
    Point(float px, float pz) : x(px), z(pz) {}
};
struct TrackList {
    int items[3];
    int bounces[3];
};
struct BallPath {
    Ball ball;              /* 0x000 */
    char pad1e0[0x244 - sizeof(Ball)];
    float gravity;          /* 0x244 */
    float wind;             /* 0x248 */
    char pad24c[0x26c - 0x24c];
    TrackList track;        /* 0x26c */
};
struct Court {
    char pad0000[0x1340];
    float min_x, max_x;     /* 0x1340 */
    float min_z, max_z;     /* 0x1348 */
};
extern "C" {
extern char __vt__10C_000c24a8;
extern Court *DAT_003e95e0;
void *FUN_0004c898(void *to, const void *from);
void *FUN_0005931c(void *to, const void *from);
void FUN_0008f2ac(TrackList *track, int count);
void FUN_0008f568(const char *, ...); /* prints a failed assertion */
extern const char DAT_00378890[], DAT_003788e0[]; /* the message and the file of an assertion */
extern const char DAT_003789f4[], DAT_00378a0c[];
void FUN_0008f3b8(TrackList *track, int index, bool inside, int state, Vec4 position);
void *FUN_000917c8(void *to, const void *from);
void *FUN_000918c8(void *to, const void *from);
void *FUN_000c5c78(Ball *ball, int flag);
void FUN_000c6270(float gravity, float wind, Ball *ball, int flag);
}

#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_0008f568(DAT_00378890, text, DAT_003788e0, line); for (;;) {} }

extern "C" void FUN_00091e14(BallPath *self, int index, int state)
{
    Point low(DAT_003e95e0->min_x, DAT_003e95e0->min_z);
    Point high(DAT_003e95e0->max_x, DAT_003e95e0->max_z);
    ASSERT(low.x <= high.x, DAT_003789f4, 818);
    ASSERT(low.z <= high.z, DAT_00378a0c, 819);
    FUN_0008f2ac(&self->track, index);
    Ball ball;
    ball.vtable = &__vt__10C_000c24a8;
    ball.state = self->ball.state;
    FUN_0004c898(&ball.position, &self->ball.position);
    FUN_0004c898(&ball.velocity, &self->ball.velocity);
    FUN_0004c898(&ball.v30, &self->ball.v30);
    FUN_0004c898(&ball.v40, &self->ball.v40);
    FUN_0005931c(&ball.m50, &self->ball.m50);
    FUN_0005931c(&ball.m90, &self->ball.m90);
    FUN_0005931c(&ball.md0, &self->ball.md0);
    ball.values[0] = self->ball.values[0];
    ball.values[1] = self->ball.values[1];
    ball.values[2] = self->ball.values[2];
    ball.values[3] = self->ball.values[3];
    ball.values[4] = self->ball.values[4];
    ball.values[5] = self->ball.values[5];
    ball.values[6] = self->ball.values[6];
    ball.values[7] = self->ball.values[7];
    ball.values[8] = self->ball.values[8];
    FUN_000918c8(&ball.kind, &self->ball.kind);
    FUN_000917c8(&ball.spin, &self->ball.spin);
    ball.f1d0 = self->ball.f1d0;
    ball.bounces = self->ball.bounces;
    ball.state = state;
    while (true) {
        bool inside = true;
        Vec4 position = ball.position;
        const Vec4 *point = &position;
        if (point->x < low.x || point->x > high.x || point->z < low.z || point->z > high.z)
            inside = false;
        FUN_0008f3b8(&self->track, index, inside, ball.state, ball.position);
        if (ball.bounces >= 2 || ball.state == 2 || ball.state == 3)
            break;
        index++;
        FUN_000c6270(self->gravity, self->wind, &ball, 0);
    }
    FUN_000c5c78(&ball, -1);
}
