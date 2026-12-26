/* HSTMATCH module=EBOOT.BIN start=0x00124bf8 end=0x00125200 symbol=FUN_00124bf8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Places the camera of a slot after a row of the cut table: eye and target follow two camera points, the yaw of the row
   is turned towards the player or the ball, and the row gives the field of view. */
#pragma inline_depth(8)
#include "hst/actor_state.h"
#include "hst/chara_player.h"

#define RAD_TO_DEG 57.29578f
#define DEG_TO_RAD 0.017453292f
#define CUT_ID_BEHIND 400      /* row whose yaw follows the camera point of the player */
#define STATE_TURN_LIMIT 192   /* states below it turn with the model of the player */

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

/* Row of the cut table as the camera placement reads it. */
struct CutRow {
    float yaw;              /* 0x00 degrees */
    float height;           /* 0x04 */
    float fov;              /* 0x08 */
    float eyeHeight;        /* 0x0c */
    float targetHeight;     /* 0x10 */
    float offsetX;          /* 0x14 */
    float offsetZ;          /* 0x18 */
    char pad1c[0x44 - 0x1c];
    short id;               /* 0x44 */
    char pad46[4];
    signed char eyePoint;   /* 0x4a */
    signed char targetPoint; /* 0x4b */
};

struct CutCamera {
    char pad00[0x40];
    Vec4 eye;               /* 0x40 */
    char pad50[0x10];
    Vec4 target;            /* 0x60 */
    char pad70[0x10];
    float fov;              /* 0x80 */
};

struct CutActor {
    char pad00[0x3c];
    CutCamera *cameras[3];  /* 0x3c */
    CutRow *rows[3];        /* 0x48 */
    char pad54[4];
    int state;              /* 0x58 */
    char pad5c[0x84 - 0x5c];
    float elapsed;          /* 0x84 */
    float duration;         /* 0x88 */
};

struct CutEnv {
    char pad00[0x8c];
    int mode;               /* 0x8c */
    char pad90[0x128 - 0x90];
    int turn;               /* 0x128 */
};

struct CutGame {
    char pad00[0x70];
    CharaPlayer *players[4]; /* 0x70 */
};

extern CutEnv *DAT_00340284;
extern CutGame *DAT_003386b0;
extern const Mat4 DAT_002bc410;

extern "C" {
Vec4 FUN_00125200(CutActor *, int, int);
void *FUN_001317bc(CutEnv *, int);
float FUN_0016a508(float, void *);
float FUN_0016a5b8(float, void *);
float FUN_00169f08(const Vec4 *, const Vec4 *);
const Mat4 *FUN_00093818(MotionModel *);
void FUN_00022548(Vec4 *, const Mat4 *, const Vec4 *);
void FUN_0004d2cc(float, Mat4 *, const Mat4 *);
void FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_000224d8(const Vec4 *, const Vec4 *);
float FUN_00022e44(float);
void FUN_000609f8(CutCamera *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022418(&r, &a, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022434(&r, &a, &b); return r; }
inline float Length(const Vec4 &v) { return FUN_00022e44(FUN_000224d8(&v, &v)); }

inline float SideAngle(float x)
{
    float angle = 0.0f;
    if (x > 0.0f)
        angle = 180.0f;
    return angle;
}

extern "C" void FUN_00124bf8(CutActor *self, int slot, CutRow *row)
{
    self->rows[slot] = row;
    Vec4 eye(0.0f, 0.0f, 0.0f, 1.0f);
    Vec4 target(0.0f, 0.0f, 0.0f, 1.0f);
    eye = FUN_00125200(self, row->eyePoint, -1);
    target = FUN_00125200(self, row->targetPoint, row->eyePoint);
    float height = row->height;
    float eyeHeight = row->eyeHeight;
    float targetHeight = row->targetHeight;
    void *player = FUN_001317bc(DAT_00340284, row->eyePoint);
    if (player) {
        height = FUN_0016a508(height, player);
        eyeHeight = FUN_0016a5b8(eyeHeight, player);
        targetHeight = FUN_0016a5b8(targetHeight, player);
    }
    Vec4 back;
    float yaw;
    if (row->eyePoint == 1 || row->eyePoint == 2) {
        if (FUN_00125200(self, 3, -1).z > 0.0f)
            yaw = 180.0f + row->yaw;
        else
            yaw = row->yaw;
    } else if (eye.z > 0.0f) {
        yaw = 180.0f + row->yaw;
    } else {
        yaw = row->yaw;
    }
    int turn = DAT_00340284->mode == 2 ? DAT_00340284->turn : -1;
    if (row->id == CUT_ID_BEHIND) {
        if (FUN_00125200(self, 5, -1).z > 0.0f)
            yaw = 180.0f + row->yaw;
        else
            yaw = row->yaw;
    } else if (row->eyePoint == 14) {
        float angle = RAD_TO_DEG * FUN_00169f08(&eye, &target);
        if (row->targetPoint == 14)
            angle = SideAngle(eye.x);
        yaw = row->yaw + angle;
    } else if (self->state < STATE_TURN_LIMIT && turn >= 0) {
        Mat4 m = *FUN_00093818(DAT_003386b0->players[turn]->model);
        m.r3 = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
        Vec4 dir(0.0f, 0.0f, 1.0f, 1.0f);
        FUN_00022548(&dir, &m, &dir);
        yaw = row->yaw + RAD_TO_DEG * FUN_00169f08(&Vec4(0.0f, 0.0f, 0.0f, 1.0f), &dir);
    }
    Mat4 rot = DAT_002bc410;
    rot.r3 = Vec4(0.0f, -eyeHeight, height, 1.0f);
    FUN_0004d2cc(DEG_TO_RAD * yaw, &rot, &rot);
    back = rot.r3;
    Vec4 offset(row->offsetX, 0.0f, row->offsetZ, 0.0f);

    self->cameras[slot]->eye = eye + back + offset;
    self->cameras[slot]->target = target + Vec4(0.0f, -targetHeight, 0.0f, 0.0f) + offset;
    FUN_000609f8(self->cameras[slot]);
    float fov = row->fov;
    if (self->state == 0 && self->elapsed > 0.0f && self->elapsed < self->duration) {
        float d = Length(eye - target);
    }
    self->cameras[slot]->fov = fov;
}
