/* HSTMATCH module=hstp_trans_main.prx start=0x00139740 end=0x00139bd4 symbol=FUN_00139740 lang=c++ */
/* Reconstruction by an AI agent: port of camera_follow_target_0012e1e8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Moves the camera with the followed position: outside mode 3 the focus is clamped to the level bounds, eased and
   the eye placed at a rotated offset; in mode 3 the pad moves the eye sideways around the position. */
#pragma inline_depth(8)
#define HST_SHARING_MAIN
#include "hst/vec4_math.h"

/* Level bounds the camera focus is kept inside. */
struct Limits {
    char pad[0x1300];
    float xmin, xmax, zmin, zmax;
};
struct FollowCamera {
    char pad00[0x70];
    Vec4 focus;
    Vec4 prevFocus;
    Vec4 target;
    Vec4 eye;
    char padb0[0x38];
    float angleDeg;
};
struct Pad {
    char pad0[0x8a];
    signed char a0 : 2;
    signed char a1 : 2;
    signed char a2 : 2;
    signed char a3 : 2;
};

extern "C" {
extern int DAT_003e48b8;      /* camera mode */
extern float DAT_003e48bc;    /* height added to the focus */
extern Limits *DAT_003e48b4;
extern float DAT_00381f58;
extern float DAT_00381f50;    /* distance */
extern float DAT_00381f54;    /* tilt in degrees */
extern float DAT_00381fb0;    /* highest eye position of mode 3 */
extern Mat4 DAT_002cc260;
extern Pad *DAT_003751d4;
void FUN_00022494(float, Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0004d5f0(Mat4 *, Mat4 *, float);
void FUN_0004d644(Mat4 *, Mat4 *, float);
}

static inline float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline float ClampRef(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

extern "C" void FUN_00139740(FollowCamera *self, const Vec4 *pos)
{
    if (DAT_003e48b8 != 3) {
        self->prevFocus.x = self->focus.x;
        self->prevFocus.y = self->focus.y;
        self->prevFocus.z = self->focus.z;
        self->prevFocus.w = self->focus.w;
        self->focus.x = pos->x;
        self->focus.y = pos->y;
        self->focus.z = pos->z;
        self->focus.w = pos->w;
        self->focus.y += DAT_003e48bc;
        Vec4 p = self->focus;
        p.x = Clamp(p.x, DAT_003e48b4->xmin, DAT_003e48b4->xmax);
        p.z = Clamp(p.z, DAT_003e48b4->zmin, DAT_003e48b4->zmax);
        self->focus = p;
        FUN_00022494(DAT_00381f58, &self->target, &self->focus, &self->target);
        Vec4 offset;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = DAT_00381f50;
        offset.w = 0.0f;
        Mat4 m;
        FUN_0004d5f0(&m, &DAT_002cc260, DAT_00381f54 * 0.017453292f);
        FUN_0004d644(&m, &m, self->angleDeg * 0.017453292f);
        Vec4Transform(&offset, &m, &offset);
        self->eye = self->target + offset;
    } else {
        Vec4 dir = *pos - self->eye;
        dir.y = 0.0f;
        SetDirection(dir, dir);
        Vec4 side = Cross(DAT_002cc260.r1, dir);
        float move = 0.0f;
        if (DAT_003751d4->a0 == 1)
            move = -0.5f;
        else if (DAT_003751d4->a1 == 1)
            move = 0.5f;
        float raise = 0.0f;
        float y = self->eye.y + raise;
        y = ClampRef(y, -DAT_00381f50 * 0.9f, DAT_00381fb0);
        self->eye += side * move;
        self->eye = self->eye * 0.5f + self->target * 0.5f;
        Vec4 back;
        SetDirection(back, self->eye - *pos);
        self->eye = *pos + back * DAT_00381f50;
        self->eye.y = y;
        self->target.x = pos->x;
        self->target.y = pos->y;
        self->target.z = pos->z;
        self->target.w = pos->w;
    }
}
