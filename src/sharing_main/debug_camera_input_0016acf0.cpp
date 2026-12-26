/* HSTMATCH module=hstp_trans_main.prx start=0x0016acf0 end=0x0016b9d8 symbol=FUN_0016acf0 lang=c++ data=0x00385d0c */
/* Twin of src/eboot/debug_camera_input_0015e764.cpp with the Sharing module's addresses; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (lane p4, Claude Sonnet 5.6) from an earlier draft (lane big3), corrected against the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: operator- returns a Vec4 built from the components while the other operators return their local */
/* Per-frame input of the debug camera: speed steps, turning around the target or on the spot, moving along the view,
   field of view, roll and the clip planes; at last the camera follows the chosen target. */
#pragma inline_depth(8)
#include "hst/pad_state.h"

#define Navigate FUN_0016b9d8
#define Repeat FUN_0001e794
#define Vec4Add FUN_00022440
#define Vec4Sub FUN_0002245c
#define Vec4Scale FUN_000224c0
#define Vec4Dot FUN_00022500
#define Vec4Cross FUN_00022520
#define Vec4Normalize FUN_00022540
#define ArcCosine FUN_0000c5d4
#define CameraTurn FUN_00062054
#define CameraMove FUN_00061e34
#define CameraRebuild FUN_0006187c
#define CameraSetFov FUN_0016c3c8
#define FindTarget FUN_0016c5e4
#define UP DAT_002cc270
#define COUNT_UP DAT_003ea450
#define COUNT_DOWN DAT_003ea454
#define COUNT_LEFT DAT_003ea458
#define COUNT_RIGHT DAT_003ea45c
#define FIRST_PAD DAT_003751d4

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4 operator+(const Vec4 &b) const;
    Vec4 operator-(const Vec4 &b) const;
    Vec4 operator*(float s) const;
    Vec4 Cross(const Vec4 &b) const;
    Vec4 Normalized() const;
} __attribute__((aligned(16)));

struct DebugCamera {
    char pad00[0x20];
    Vec4 up;                /* 0x20 */
    Vec4 direction;         /* 0x30 */
    Vec4 position;          /* 0x40 */
    float distance;         /* 0x50 */
    char pad54[0x60 - 0x54];
    Vec4 target;            /* 0x60 */
    float roll;             /* 0x70 */
    char pad74[0x80 - 0x74];
    float fov;              /* 0x80 */
    float nearPlane;        /* 0x84 */
    float farPlane;         /* 0x88 */
    char pad8c[0x94 - 0x8c];
    int speedStep;          /* 0x94 */
    int held;               /* 0x98 */
    float speed;            /* 0x9c */
    char pada0[0xa4 - 0xa0];
    bool locked;            /* 0xa4 */
    bool moving;            /* 0xa5 */
    bool visible;           /* 0xa6 */
    bool rolling;           /* 0xa7 */

    Vec4 GetUp() const { return up; }
    Vec4 GetDirection() const { return direction; }
    Vec4 GetPosition() const { return position; }
    inline Vec4 GetLook() const;
    inline Vec4 GetTarget() const;
    inline void Move(const Vec4 &way);
    float GetFov() const { return fov; }
    float GetRoll() const { return roll; }
    float GetNear() const { return nearPlane; }
    float GetFar() const { return farPlane; }
};

extern "C" {
void Navigate(DebugCamera *, PadState *);
bool Repeat(PadState *, int *count, int mask);
Vec4 *Vec4Add(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *Vec4Sub(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *Vec4Scale(Vec4 *, const Vec4 *, float);
float Vec4Dot(const Vec4 *, const Vec4 *);
Vec4 *Vec4Cross(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *Vec4Normalize(Vec4 *, const Vec4 *);
float ArcCosine(float);
void CameraTurn(DebugCamera *, const Vec4 &axis, float angle);
void CameraMove(DebugCamera *, const Vec4 &move);
void CameraRebuild(DebugCamera *);
void CameraSetFov(DebugCamera *, float fov);
Vec4 FindTarget(DebugCamera *);
float fabsf(float);
float sqrtf(float);
extern Vec4 UP;
extern int COUNT_UP, COUNT_DOWN, COUNT_LEFT, COUNT_RIGHT;
extern PadState *FIRST_PAD;
}

#define DEGREE 0.0174532925f
#define PI 3.14159265f
#define TOLERANCE 0.0005f

enum { PAD_UP = 0x10, PAD_RIGHT = 0x20, PAD_DOWN = 0x40, PAD_LEFT = 0x80 };

inline Vec4 Vec4::operator+(const Vec4 &b) const
{
    Vec4 r;
    Vec4Add(&r, this, &b);
    return r;
}

inline Vec4 Vec4::operator-(const Vec4 &b) const
{
    Vec4 r;
    Vec4Sub(&r, this, &b);
    return Vec4(r.x, r.y, r.z, r.w);
}

inline Vec4 Vec4::operator*(float s) const
{
    Vec4 r;
    Vec4Scale(&r, this, s);
    return r;
}

inline Vec4 Vec4::Cross(const Vec4 &b) const
{
    Vec4 r;
    Vec4Cross(&r, this, &b);
    return r;
}

inline Vec4 Vec4::Normalized() const
{
    Vec4 r;
    Vec4Normalize(&r, this);
    r.w = 0.0f;
    return r;
}

inline Vec4 DebugCamera::GetLook() const { return GetDirection() * distance; }
inline Vec4 DebugCamera::GetTarget() const { return position + direction * distance; }

inline void DebugCamera::Move(const Vec4 &way)
{
    position = GetPosition() + way;
    CameraRebuild(this);
}

template <class T, class L, class H> inline T Clamp(const T &v, const L &low, const H &high)
{
    return v < low ? low : v > high ? high : v;
}

inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }
inline int Sign(float v) { return v ? v < 0.0f ? -1 : 1 : 0; }
inline float ToRadians(float degrees) { return DEGREE * degrees; }
inline float WrapAngle(float angle)
{
    return angle > PI ? angle - 2 * PI : angle < -PI ? angle + 2 * PI : angle;
}


extern "C" void FUN_0016acf0(DebugCamera *self, PadState *pad)
{
    Navigate(self, pad);
    float speeds[5] = { 5.0f, 1.0f, 0.5f, 0.2f, 0.05f };
    if (pad->byte8a.st0 == 1) {
        int old = self->speedStep;
        bool changed = false;
        if (Repeat(pad, &COUNT_UP, PAD_UP)) {
            self->speedStep--;
            changed = true;
        }
        if (Repeat(pad, &COUNT_DOWN, PAD_DOWN)) {
            self->speedStep++;
            changed = true;
        }
        if (changed) {
            self->speedStep = Clamp(self->speedStep, 0, 4U);
            if (self->speedStep != old)
                self->held = 0;
        }
    }
    self->speed = self->held / 10.0f + speeds[self->speedStep];
    float step = 0.5f * self->speed;
    float turn = sqrtf(8.0f * self->speed);
    bool zoom = pad->byte8a.st0 == 1;
    bool move = pad->byte8b.st3 == 1;
    bool planes = pad->byte8b.st0 == 1;
    if (!zoom && !move && !planes) {
        float amount = pad->stickY * turn * (self->moving ? 1.0f : -1.0f);
        if (fabsf(amount) > TOLERANCE) {
            Vec4 direction = self->GetLook().Normalized();
            float left = ArcCosine(fabsf(Clamp(Vec4Dot(&direction, &UP), -1.0f, 1.0f)));
            float angle = ToRadians(amount);
            bool below = !(direction.y > 0.0f);
            if (fabsf(angle) < left || (below && angle < 0.0f) || (!below && angle > 0.0f)) {
                CameraTurn(self, self->GetLook().Cross(self->GetUp()).Normalized(), angle);
            }
        }
        amount = pad->stickX * turn * (self->moving ? 1.0f : -1.0f);
        if (fabsf(amount) > TOLERANCE)
            CameraTurn(self, UP, ToRadians(amount));
        if (pad->byte8a.st1 == 0)
            self->visible = !self->visible;
    } else if (!zoom && move && !planes) {
        float amount = -pad->stickY * step;
        if (fabsf(amount) > TOLERANCE) {
            if (!self->moving)
                CameraMove(self, self->GetLook().Normalized() * amount);
            else
                self->Move(self->GetLook().Normalized() * amount);
        }
        amount = -pad->stickX * step;
        if (fabsf(amount) > TOLERANCE) {
            CameraMove(self, self->GetLook().Cross(self->GetUp()).Normalized() * amount);
        }
    } else if (zoom && !move && !planes) {
        float amount = FIRST_PAD->stickY * step;
        if (amount != 0.0f)
            CameraSetFov(self, self->GetFov() + sqrtf(fabsf(amount)) * Sign(amount));
    } else if (zoom && move && !planes) {
        float amount = pad->stickY * step;
        if (fabsf(amount) > TOLERANCE) {
            CameraMove(self, self->GetUp().Normalized() * amount);
        }
        if (self->rolling) {
            float amount = -pad->stickX * turn;
            if (fabsf(amount) > TOLERANCE) {
                self->roll = WrapAngle(ToRadians(amount) + self->GetRoll());
                CameraRebuild(self);
            }
        }
        if (pad->byte8a.st1 == 0) {
            self->roll = 0.0f;
            CameraRebuild(self);
        }
    } else if (!move && planes) {
        float way = 0.0f;
        if (Repeat(pad, &COUNT_UP, PAD_UP))
            way = 1.0f;
        if (Repeat(pad, &COUNT_DOWN, PAD_DOWN))
            way = -1.0f;
        if (way != 0.0f)
            self->nearPlane = Max(0.2f * (way * step) + self->GetNear(), 0.0f);
        way = 0.0f;
        if (Repeat(pad, &COUNT_LEFT, PAD_LEFT))
            way = -1.0f;
        if (Repeat(pad, &COUNT_RIGHT, PAD_RIGHT))
            way = 1.0f;
        if (way != 0.0f)
            self->farPlane = Max(2.0f * (way * step) + self->GetFar(), 0.0f);
    }
    if (self->locked) {
        self->target = FindTarget(self);
        CameraRebuild(self);
    } else if (self->moving) {
        CameraMove(self, FindTarget(self) - self->GetTarget());
    }
}
