/* HSTMATCH module=hstp_trans_main.prx start=0x001fb818 end=0x001fbc18 symbol=FUN_001fb818 lang=c++ */
/* Reconstruction by an AI agent: port of camera_set_view_001ed4a8.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/prize_camera.h"

typedef PrizeVec4 V4;

struct M4 {
    V4 r0, r1, r2, r3;
};

/* Global context; flip selects which tilt angle is used. */
struct Ctx {
    char pad[0x521];
    unsigned char flip; /* 0x521 */
};

extern "C" {
extern M4 DAT_002cc260;
Ctx *FUN_001fc5c8(void);
void FUN_0004d5f8(M4 *, M4 *, float);
void FUN_00022540(V4 *, const V4 *);
void FUN_00022520(V4 *, const V4 *, const V4 *);
void FUN_00022598(M4 *, M4 *, const M4 *);
void FUN_000224c0(V4 *, const V4 *, float);
void FUN_00022440(V4 *, const V4 *, const V4 *);
void FUN_0006187c(PrizeCamera *);
void FUN_00061f00(PrizeCamera *, const V4 *, float);
void FUN_001fbc18(...);
extern const char DAT_003963d4[], DAT_00396400[], DAT_00396428[];
}

inline V4 Direction(const V4 &v)
{
    V4 r;
    FUN_00022540(&r, &v);
    r.w = 0.0f;
    return r;
}

inline V4 operator*(const V4 &v, float s)
{
    V4 r;
    FUN_000224c0(&r, &v, s);
    return r;
}

inline V4 operator+(const V4 &a, const V4 &b)
{
    V4 r;
    FUN_00022440(&r, &a, &b);
    return r;
}

/* Selects entry idx: copies its fov and clip planes, sets the target to pos raised by the entry's offset, and
   puts the eye at the entry's distance along a direction built from dir and the tilt rotation (tilt_win when
   flip is set, else tilt). */
extern "C" void FUN_001fb818(PrizeCamera *self, const V4 *pos, const V4 *dir, int idx)
{
    V4 p = *pos;
    V4 d = *dir;
    if (idx < 0 || (unsigned)idx >= 2) {
        FUN_001fbc18(DAT_003963d4, DAT_00396400, DAT_00396428, 480);
        for (;;) {}
    }
    self->unk94 = 0;
    self->sel = idx;
    PrizeCamEntry *e = &self->ent[idx];
    self->fov_x = e->fov_x;
    self->near_plane = e->near_plane;
    self->far_plane = e->far_plane;
    p.y += e->offset_y;
    self->target = p;
    M4 rot = DAT_002cc260;
    if (FUN_001fc5c8()->flip)
        FUN_0004d5f8(&rot, &rot, e->tilt_win);
    else
        FUN_0004d5f8(&rot, &rot, e->tilt);
    M4 m = DAT_002cc260;
    m.r2 = d;
    FUN_00022540(&m.r1, &m.r1);
    m.r1.w = 0.0f;
    FUN_00022520(&m.r0, &m.r1, &m.r2);
    FUN_00022540(&m.r0, &m.r0);
    m.r0.w = 0.0f;
    FUN_00022520(&m.r2, &m.r0, &m.r1);
    m.r3 = m.r3;
    FUN_00022598(&m, &m, &rot);
    self->eye = p + Direction(m.r2) * e->distance;
    FUN_0006187c(self);
    FUN_00061f00(self, &DAT_002cc260.r1, e->default_angle_y);
    FUN_0006187c(self);
}
