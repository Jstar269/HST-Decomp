/* HSTMATCH module=hstp_trans_main.prx start=0x002252e0 end=0x00225aa4 symbol=FUN_002252e0 lang=c++ */
/* Reconstruction by an AI agent: port of camera_shake_002162dc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/camera_shake_002162dc.cpp. */
#pragma inline_depth(8)

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x0, float y0, float z0, float w0) : x(x0), y(y0), z(z0), w(w0) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct Fade {
    float now;
    float end;
    int kind;
    int unk0c;
    int unk10;
};

extern "C" {
extern const Vec4 DAT_002cc260;
extern int DAT_00397e58, DAT_00397e5c;
double FUN_0000b078(double);
double FUN_0000b7b4(double);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
float FUN_00022500(const Vec4 *, const Vec4 *);
void FUN_00022540(Vec4 *, const Vec4 *);
void FUN_00022570(Vec4 *, const Mat4 *, const Vec4 *);
float FUN_00022e6c(float);
void FUN_0004d5f0(Mat4 *, const Vec4 *, float);
void FUN_0004d644(Mat4 *, const Vec4 *, float);
void FUN_0017454c(Fade *);
void FUN_00174574(Fade *, int);
void FUN_001745b4(Fade *, const float *, const float *, const int *);
float FUN_001745f4(Fade *, const float *, const float *, const int *);
float FUN_001760cc(const Vec4 *, const Vec4 *);
float FUN_001760e8(const Vec4 *, const Vec4 *);
}

inline Vec4 Add(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022440(&r, &a, &b);
    return r;
}

inline Vec4 Scale(const Vec4 &a, float s)
{
    Vec4 r;
    FUN_000224c0(&r, &a, s);
    return r;
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    return Add(a, b);
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_0002245c(&r, &a, &b);
    return r;
}

inline Vec4 operator-(const Vec4 &v)
{
    return Vec4(-v.x, -v.y, -v.z, -v.w);
}

inline Vec4 UnitOf(const Vec4 &v)
{
    Vec4 r;
    FUN_00022540(&r, &v);
    r.w = 0.0f;
    return r;
}

inline Vec4 Normalize(const Vec4 &v)
{
    return UnitOf(v);
}

inline float Length(const Vec4 &v)
{
    return FUN_00022e6c(FUN_00022500(&v, &v));
}

struct Camera;
extern "C" void FUN_0006187c(Camera *);

struct Camera {
    char pad00[0x10];
    Mat4 m;                /* 0x10 the third row is the direction, the fourth the place */
    float distance;        /* 0x50 */
    Vec4 target;           /* 0x60 */
    Vec4 GetPos() const { return m.r3; }
    Vec4 GetDir() const { return m.r2; }
    Vec4 Along(float n) const { return Scale(GetDir(), n); }
    Vec4 GetWay() const { return Along(distance); }
    Vec4 GetLook() const { return Add(m.r3, Scale(m.r2, distance)); }
    void Move(const Vec4 &v) { m.r3 = GetPos() + v; }
};

struct Shake {
    char pad00[0x10];
    float time;            /* 0x10 below 0: off */
    char pad14[0xc];
    Vec4 shift;            /* 0x20 what the last frame took away from the place */
    float angleY;          /* 0x30 */
    float angleX;          /* 0x34 */
    float end;             /* 0x38 */
    float strength;        /* 0x3c */
    float strengthEnd;     /* 0x40 */
};

#define HALF_PI 1.5707964f

/* Shakes the camera for one frame: gives back the shift of the last frame, then moves the place by a new one. */
extern "C" void FUN_002252e0(Shake *self, Camera *camera)
{
    if (self->time < 0.0f)
        return;
    if (self->time >= self->end) {
        camera->Move(self->shift);
        camera->target = Add(camera->GetPos(), Normalize(camera->GetWay()));
        FUN_0006187c(camera);
        self->shift.x = 0.0f;
        self->shift.y = 0.0f;
        self->shift.z = 0.0f;
        self->shift.w = 1.0f;
        self->angleY = 0.0f;
        self->angleX = 0.0f;
        self->time = -1.0f;
    } else {
        Fade fade;
        Mat4 turn;
        Vec4 up;
        Vec4 side;
        camera->Move(self->shift);
        camera->target = Add(camera->GetPos(), Normalize(camera->GetWay()));
        FUN_0006187c(camera);
        FUN_0017454c(&fade);
        FUN_001745b4(&fade, &self->time, &self->end, &DAT_00397e5c);
        float length = Length(camera->GetPos() - camera->GetLook());
        float z = (float)(length * (FUN_001745f4(&fade, &self->strength, &self->strengthEnd, &DAT_00397e58) *
                                    FUN_0000b7b4((float)((int)(210.0f * self->time) % 360))) / 6.0);
        float y = (float)(length * (FUN_001745f4(&fade, &self->strength, &self->strengthEnd, &DAT_00397e58) *
                                    FUN_0000b078((float)((int)(210.0f * self->time) % 360))) / 6.0);
        self->angleY = FUN_001760cc(&camera->GetPos(), &camera->GetLook());
        self->angleX = FUN_001760e8(&camera->GetPos(), &camera->GetLook());
        up = Vec4(0.0f, y, 0.0f, 1.0f);
        FUN_0004d5f0(&turn, &DAT_002cc260, self->angleX - HALF_PI);
        FUN_00022570(&up, &turn, &up);
        side = Vec4(0.0f, 0.0f, z, 1.0f);
        FUN_0004d644(&turn, &DAT_002cc260, self->angleY - HALF_PI);
        FUN_00022570(&side, &turn, &side);
        self->shift = up + side;
        camera->Move(-self->shift);
        self->time += 2.0f;
        FUN_00174574(&fade, -1);
    }
}
