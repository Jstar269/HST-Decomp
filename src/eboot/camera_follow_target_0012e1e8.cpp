/* HSTMATCH module=EBOOT.BIN start=0x0012e1e8 end=0x0012e67c symbol=FUN_0012e1e8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Moves the camera with the followed position: outside mode 3 the focus is clamped to the level bounds, eased and
   the eye placed at a rotated offset; in mode 3 the pad moves the eye sideways around the position. */
#pragma inline_depth(8)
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
extern int DAT_0033b578;      /* camera mode */
extern float DAT_0033b57c;    /* height added to the focus */
extern Limits *DAT_0033b574;
extern float DAT_002dade4;
extern float DAT_002daddc;    /* distance */
extern float DAT_002dade0;    /* tilt in degrees */
extern float DAT_002dadec;    /* highest eye position of mode 3 */
extern Mat4 DAT_002bc410;
extern Pad *DAT_002cfc8c;
void FUN_0002246c(float, Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0004d278(Mat4 *, Mat4 *, float);
void FUN_0004d2cc(Mat4 *, Mat4 *, float);
}

static inline float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline float ClampRef(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

extern "C" void FUN_0012e1e8(FollowCamera *self, const Vec4 *pos)
{
    if (DAT_0033b578 != 3) {
        self->prevFocus.x = self->focus.x;
        self->prevFocus.y = self->focus.y;
        self->prevFocus.z = self->focus.z;
        self->prevFocus.w = self->focus.w;
        self->focus.x = pos->x;
        self->focus.y = pos->y;
        self->focus.z = pos->z;
        self->focus.w = pos->w;
        self->focus.y += DAT_0033b57c;
        Vec4 p = self->focus;
        p.x = Clamp(p.x, DAT_0033b574->xmin, DAT_0033b574->xmax);
        p.z = Clamp(p.z, DAT_0033b574->zmin, DAT_0033b574->zmax);
        self->focus = p;
        FUN_0002246c(DAT_002dade4, &self->target, &self->focus, &self->target);
        Vec4 offset;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = DAT_002daddc;
        offset.w = 0.0f;
        Mat4 m;
        FUN_0004d278(&m, &DAT_002bc410, DAT_002dade0 * 0.017453292f);
        FUN_0004d2cc(&m, &m, self->angleDeg * 0.017453292f);
        Vec4Transform(&offset, &m, &offset);
        self->eye = self->target + offset;
    } else {
        Vec4 dir = *pos - self->eye;
        dir.y = 0.0f;
        SetDirection(dir, dir);
        Vec4 side = Cross(DAT_002bc410.r1, dir);
        float move = 0.0f;
        if (DAT_002cfc8c->a0 == 1)
            move = -0.5f;
        else if (DAT_002cfc8c->a1 == 1)
            move = 0.5f;
        float raise = 0.0f;
        float y = self->eye.y + raise;
        y = ClampRef(y, -DAT_002daddc * 0.9f, DAT_002dadec);
        self->eye += side * move;
        self->eye = self->eye * 0.5f + self->target * 0.5f;
        Vec4 back;
        SetDirection(back, self->eye - *pos);
        self->eye = *pos + back * DAT_002daddc;
        self->eye.y = y;
        self->target.x = pos->x;
        self->target.y = pos->y;
        self->target.z = pos->z;
        self->target.w = pos->w;
    }
}
