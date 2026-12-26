/* HSTMATCH module=EBOOT.BIN start=0x001ed87c end=0x001ede70 symbol=FUN_001ed87c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (sibling of camera_set_view_001ed4a8.cpp); exact match verified; names and types await human review. */
#include "hst/prize_camera.h"

typedef PrizeVec4 V4;

struct M4 {
    V4 r0, r1, r2, r3;
};

struct Viewport;
struct Lights;

#define DEG_TO_RAD (3.14159265f / 180.0f)

extern "C" {
extern M4 DAT_002bc410;
extern Viewport *DAT_003313c4;
extern Lights *DAT_00338714;
extern const char DAT_002ee4a8[], DAT_002ee4b0[], DAT_002ee4b8[], DAT_002ee4c8[], DAT_002ee4d8[], DAT_002ee4ec[];
int FUN_00065740(void *, const char *, int);
float FUN_000657e4(void *, const char *, int);
void FUN_0005bbd4(Viewport *, float, float, float, float, float, float);
void FUN_0005cc18(Lights *, int, V4 *, V4 *);
void FUN_0005c7a4(Lights *, int, const V4 *);
void FUN_0005bc58(Lights *);
void FUN_0004d2cc(M4 *, M4 *, float);
void FUN_00022418(V4 *, const V4 *, const V4 *);
void FUN_00022498(V4 *, const V4 *, float);
void FUN_000224f8(V4 *, const V4 *, const V4 *);
void FUN_00022518(V4 *, const V4 *);
void FUN_00022548(V4 *, const M4 *, const V4 *);
void FUN_000609f8(PrizeCamera *);
}

inline V4 Direction(const V4 &v)
{
    V4 r;
    FUN_00022518(&r, &v);
    r.w = 0.0f;
    return r;
}

inline V4 operator*(const V4 &v, float s)
{
    V4 r;
    FUN_00022498(&r, &v, s);
    return r;
}

inline V4 operator+(const V4 &a, const V4 &b)
{
    V4 r;
    FUN_00022418(&r, &a, &b);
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
extern "C" void FUN_001ed87c(PrizeCamera *self, const V4 *pos, const V4 *dir)
{
    self->unk94 = 1;
    int x, y;
    float distance, angle;
    if (self->unke9) {
        x = FUN_00065740(self->res, DAT_002ee4a8, 2);
        y = FUN_00065740(self->res, DAT_002ee4b0, 2);
        distance = FUN_000657e4(self->res, DAT_002ee4b8, 2);
        FUN_000657e4(self->res, DAT_002ee4c8, 2);
        FUN_000657e4(self->res, DAT_002ee4d8, 2);
        angle = FUN_000657e4(self->res, DAT_002ee4ec, 2);
    } else {
        x = FUN_00065740(self->res, DAT_002ee4a8, 1);
        y = FUN_00065740(self->res, DAT_002ee4b0, 1);
        distance = FUN_000657e4(self->res, DAT_002ee4b8, 1);
        FUN_000657e4(self->res, DAT_002ee4c8, 1);
        FUN_000657e4(self->res, DAT_002ee4d8, 1);
        angle = FUN_000657e4(self->res, DAT_002ee4ec, 1);
    }
    V4 d, p;
    Copy(p, *pos);
    Copy(d, *dir);
    FUN_0005bbd4(DAT_003313c4, 0.0f, 0.0f, 480.0f, 272.0f, (float)x, (float)y);
    V4 light;
    V4 color;
    FUN_0005cc18(DAT_00338714, 0, &light, &color);
    M4 rot = DAT_002bc410;
    FUN_0004d2cc(&rot, &rot, DEG_TO_RAD * angle);
    V4 way;
    FUN_00022548(&way, &rot, &d);
    way.y = -light.y;
    FUN_00022518(&way, &way);
    way.w = 0.0f;
    V4 light2;
    V4 color2;
    FUN_0005cc18(DAT_00338714, 0, &light2, &color2);
    FUN_0005cc18(DAT_00338714, 1, &light2, &color2);
    FUN_0005c7a4(DAT_00338714, 0, &-way);
    FUN_0005c7a4(DAT_00338714, 1, &-way);
    Set(self->light, -way.x, -way.y, -way.z, -way.w);
    self->target = p;
    M4 m = DAT_002bc410;
    m.r2 = d;
    FUN_00022518(&m.r1, &m.r1);
    m.r1.w = 0.0f;
    FUN_000224f8(&m.r0, &m.r1, &m.r2);
    FUN_00022518(&m.r0, &m.r0);
    m.r0.w = 0.0f;
    FUN_000224f8(&m.r2, &m.r0, &m.r1);
    m.r3 = m.r3;
    self->eye = p + Direction(m.r2) * distance;
    FUN_000609f8(self);
    FUN_0005bc58(DAT_00338714);
}
