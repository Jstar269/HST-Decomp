/* HSTMATCH module=hstp_trans_main.prx start=0x0025af3c end=0x0025b460 symbol=FUN_0025af3c lang=c++ */
/* Reconstruction by an AI agent: port of actor_cull_0024ad34.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

struct Vec4 {
    float x, y, z, w;
};

/* Animation slot of an actor. */
struct Motion {
    char pad00[0x10];
};

struct Camera {
    char pad000[0x1d0];
    Vec4 eye; /* 0x1d0 */
};

struct Replay {
    char pad00[0x8c];
    int mode; /* 0x8c */
};

struct Game {
    char pad00[0x3c];
    int scene; /* 0x3c */
};

/* Person or thing beside the court. */
struct Actor {
    char pad000[0x3c];
    int kind;            /* 0x03c */
    char pad040[0xe0 - 0x40];
    Motion body;         /* 0x0e0 */
    char pad0f0[0x148 - 0xf0];
    float z;             /* 0x148 */
    char pad14c[0x290 - 0x14c];
    Motion other;        /* 0x290 */
    char pad2a0[0x454 - 0x2a0];
    int motion;          /* 0x454 */
    char pad458[0x465 - 0x458];
    u8 active;           /* 0x465 */
    u8 ready;            /* 0x466 */
    char pad467[0x4b0 - 0x467];
    u8 effect;           /* 0x4b0 */
    char pad4b1[0x4c4 - 0x4b1];
    float front;         /* 0x4c4 */
    float back;          /* 0x4c8 */
    char pad4cc[0x4e0 - 0x4cc];
    int variant;         /* 0x4e0 */
};

extern "C" {
extern Replay *DAT_003e95c4;
extern Camera *DAT_003da704;
extern Game *DAT_003e19f0;
extern Motion *DAT_003f3a78;
int FUN_0013d2b0(Replay *);
void FUN_0005ffd8(Motion *, int);
Vec4 *FUN_000562d0(Vec4 *, const Motion *);
float FUN_00056314(const Motion *);
Vec4 FUN_0002245c(const Vec4 &, const Vec4 &);
float FUN_00022500(const Vec4 *, const Vec4 *);
}

/* Draws the model that belongs to the kind of actor. */
static inline void Draw(Actor *self)
{
    if (self->active != 0 && self->ready != 0) {
        if (self->kind == 1) {
            if (self->variant == 1 && self->motion == 102)
                FUN_0005ffd8(&self->other, 0);
            else
                FUN_0005ffd8(&self->body, 0);
        } else if (self->kind == 2 || self->kind == 4) {
            FUN_0005ffd8(&self->body, 0);
        } else if (self->kind == 3 || self->kind == 5) {
            FUN_0005ffd8(&self->other, 0);
        }
    }
}

/* Draws the actor unless it stands between the camera and the court, or too close to the camera in a replay. */
extern "C" void FUN_0025af3c(Actor *self)
{
    if (DAT_003e95c4->mode == 0 || FUN_0013d2b0(DAT_003e95c4)) {
        float eye = DAT_003da704->eye.z;
        if (eye > self->front) {
            if (!(self->z > self->front))
                Draw(self);
        } else if (eye < self->back) {
            if (!(self->z < self->back))
                Draw(self);
        } else {
            Draw(self);
        }
    } else if (DAT_003e95c4->mode == 2) {
        Vec4 pos;
        FUN_000562d0(&pos, &self->body);
        Vec4 eye;
        eye.x = DAT_003da704->eye.x;
        eye.y = DAT_003da704->eye.y;
        eye.z = DAT_003da704->eye.z;
        eye.w = DAT_003da704->eye.w;
        Vec4 diff;
        diff = FUN_0002245c(eye, pos);
        float radius = FUN_00056314(&self->body);
        float dist = FUN_00022500(&diff, &diff);
        if ((3.0f + radius) * (3.0f + radius) < dist)
            Draw(self);
    } else {
        Draw(self);
    }
    if (self->effect != 0 && DAT_003e19f0->scene != 9)
        FUN_0005ffd8(DAT_003f3a78, 0);
}
