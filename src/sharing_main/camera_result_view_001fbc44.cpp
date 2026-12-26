/* HSTMATCH module=hstp_trans_main.prx start=0x001fbc44 end=0x001fc238 symbol=FUN_001fbc44 lang=c++ */
/* Reconstruction by an AI agent: port of camera_result_view_001ed87c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/prize_camera.h"

typedef PrizeVec4 V4;

struct M4 {
    V4 r0, r1, r2, r3;
};

struct Viewport;
struct Lights;

#define DEG_TO_RAD (3.14159265f / 180.0f)

extern "C" {
extern M4 DAT_002cc260;
extern Viewport *DAT_003da704;
extern Lights *DAT_003e1a54;
extern const char DAT_00396434[], DAT_0039643c[], DAT_00396444[], DAT_00396454[], DAT_00396464[], DAT_00396478[];
int FUN_00066a84(void *, const char *, int);
float FUN_00066bb0(void *, const char *, int);
void FUN_0005c85c(Viewport *, float, float, float, float, float, float);
void FUN_0005d9a4(Lights *, int, V4 *, V4 *);
void FUN_0005d42c(Lights *, int, const V4 *);
void FUN_0005c8e0(Lights *);
void FUN_0004d644(M4 *, M4 *, float);
void FUN_00022440(V4 *, const V4 *, const V4 *);
void FUN_000224c0(V4 *, const V4 *, float);
void FUN_00022520(V4 *, const V4 *, const V4 *);
void FUN_00022540(V4 *, const V4 *);
void FUN_00022570(V4 *, const M4 *, const V4 *);
void FUN_0006187c(PrizeCamera *);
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

inline V4 operator-(const V4 &v)
{
    V4 r;
    r.x = -v.x;
    r.y = -v.y;
    r.z = -v.z;
    r.w = -v.w;
    return r;
}

static inline void Set(V4 &v, float x, float y, float z, float w)
{
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
}

static inline void Copy(V4 &v, const V4 &from)
{
    v.x = from.x;
    v.y = from.y;
    v.z = from.z;
    v.w = from.w;
}

/* Places the camera for the result: the picture is moved aside, the eye stands at the result distance along dir and the
   light comes from the side. The csv row depends on the number of characters. */
extern "C" void FUN_001fbc44(PrizeCamera *self, const V4 *pos, const V4 *dir)
{
    self->unk94 = 1;
    int x, y;
    float distance, angle;
    if (self->unke9) {
        x = FUN_00066a84(self->res, DAT_00396434, 2);
        y = FUN_00066a84(self->res, DAT_0039643c, 2);
        distance = FUN_00066bb0(self->res, DAT_00396444, 2);
        FUN_00066bb0(self->res, DAT_00396454, 2);
        FUN_00066bb0(self->res, DAT_00396464, 2);
        angle = FUN_00066bb0(self->res, DAT_00396478, 2);
    } else {
        x = FUN_00066a84(self->res, DAT_00396434, 1);
        y = FUN_00066a84(self->res, DAT_0039643c, 1);
        distance = FUN_00066bb0(self->res, DAT_00396444, 1);
        FUN_00066bb0(self->res, DAT_00396454, 1);
        FUN_00066bb0(self->res, DAT_00396464, 1);
        angle = FUN_00066bb0(self->res, DAT_00396478, 1);
    }
    V4 d, p;
    Copy(p, *pos);
    Copy(d, *dir);
    FUN_0005c85c(DAT_003da704, 0.0f, 0.0f, 480.0f, 272.0f, (float)x, (float)y);
    V4 light;
    V4 color;
    FUN_0005d9a4(DAT_003e1a54, 0, &light, &color);
    M4 rot = DAT_002cc260;
    FUN_0004d644(&rot, &rot, DEG_TO_RAD * angle);
    V4 way;
    FUN_00022570(&way, &rot, &d);
    way.y = -light.y;
    FUN_00022540(&way, &way);
    way.w = 0.0f;
    V4 light2;
    V4 color2;
    FUN_0005d9a4(DAT_003e1a54, 0, &light2, &color2);
    FUN_0005d9a4(DAT_003e1a54, 1, &light2, &color2);
    FUN_0005d42c(DAT_003e1a54, 0, &-way);
    FUN_0005d42c(DAT_003e1a54, 1, &-way);
    Set(self->light, -way.x, -way.y, -way.z, -way.w);
    self->target = p;
    M4 m = DAT_002cc260;
    m.r2 = d;
    FUN_00022540(&m.r1, &m.r1);
    m.r1.w = 0.0f;
    FUN_00022520(&m.r0, &m.r1, &m.r2);
    FUN_00022540(&m.r0, &m.r0);
    m.r0.w = 0.0f;
    FUN_00022520(&m.r2, &m.r0, &m.r1);
    m.r3 = m.r3;
    self->eye = p + Direction(m.r2) * distance;
    FUN_0006187c(self);
    FUN_0005c8e0(DAT_003e1a54);
}
