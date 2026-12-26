/* HSTMATCH module=EBOOT.BIN start=0x0024ad34 end=0x0024b258 symbol=FUN_0024ad34 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern Replay *DAT_00340284;
extern Camera *DAT_003313c4;
extern Game *DAT_003386b0;
extern Motion *DAT_0034a748;
int FUN_00131cf8(Replay *);
void FUN_0005f1e8(Motion *, int);
Vec4 *FUN_00055724(Vec4 *, const Motion *);
float FUN_00055768(const Motion *);
Vec4 FUN_00022434(const Vec4 &, const Vec4 &);
float FUN_000224d8(const Vec4 *, const Vec4 *);
}

/* Draws the model that belongs to the kind of actor. */
static inline void Draw(Actor *self)
{
    if (self->active != 0 && self->ready != 0) {
        if (self->kind == 1) {
            if (self->variant == 1 && self->motion == 102)
                FUN_0005f1e8(&self->other, 0);
            else
                FUN_0005f1e8(&self->body, 0);
        } else if (self->kind == 2 || self->kind == 4) {
            FUN_0005f1e8(&self->body, 0);
        } else if (self->kind == 3 || self->kind == 5) {
            FUN_0005f1e8(&self->other, 0);
        }
    }
}

/* Draws the actor unless it stands between the camera and the court, or too close to the camera in a replay. */
extern "C" void FUN_0024ad34(Actor *self)
{
    if (DAT_00340284->mode == 0 || FUN_00131cf8(DAT_00340284)) {
        float eye = DAT_003313c4->eye.z;
        if (eye > self->front) {
            if (!(self->z > self->front))
                Draw(self);
        } else if (eye < self->back) {
            if (!(self->z < self->back))
                Draw(self);
        } else {
            Draw(self);
        }
    } else if (DAT_00340284->mode == 2) {
        Vec4 pos;
        FUN_00055724(&pos, &self->body);
        Vec4 eye;
        eye.x = DAT_003313c4->eye.x;
        eye.y = DAT_003313c4->eye.y;
        eye.z = DAT_003313c4->eye.z;
        eye.w = DAT_003313c4->eye.w;
        Vec4 diff;
        diff = FUN_00022434(eye, pos);
        float radius = FUN_00055768(&self->body);
        float dist = FUN_000224d8(&diff, &diff);
        if ((3.0f + radius) * (3.0f + radius) < dist)
            Draw(self);
    } else {
        Draw(self);
    }
    if (self->effect != 0 && DAT_003386b0->scene != 9)
        FUN_0005f1e8(DAT_0034a748, 0);
}
