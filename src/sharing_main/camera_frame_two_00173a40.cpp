/* HSTMATCH module=hstp_trans_main.prx start=0x00173a40 end=0x0017454c symbol=FUN_00173a40 lang=c++ */
/* Reconstruction by an AI agent: port of camera_frame_two_0016787c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Finds the eye and the target of a camera that shows two points at wanted places of the view: bisects the angle
   around the first point until the points are far enough apart sideways, then the distance until their heights fit. */
#pragma inline_depth(8)

#define AngleDifference FUN_00176cc0
#define Heading FUN_001760cc
#define Elevation FUN_001760e8
#define RotateYaw FUN_00176528
#define RotateYawPitch FUN_001761c4
#define Vec4Add FUN_00022440
#define Vec4Sub FUN_0002245c
#define Vec4Scale FUN_000224c0
#define Vec4Normalize FUN_00022540
#define PITCH_PART DAT_003879bc
#define YAW_PART DAT_003879c0
#define YAW_NONE DAT_003879d4
#define YAW_CLOSE DAT_003879d8
#define YAW_LOW DAT_003879dc
#define YAW_HIGH DAT_003879e0
#define YAW_LOW_LEFT DAT_003879e4
#define YAW_HIGH_LEFT DAT_003879e8
#define YAW_SIGN DAT_003879ec
#define DISTANCE_HIGH DAT_003879f0
#define DISTANCE_LOW DAT_003879f4
#define DISTANCE_CLOSE DAT_003879f8
#define DISTANCE_SIGN DAT_003879fc

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4 operator*(float s) const;
    Vec4 Normalized() const;
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct Range;

extern "C" float fabsf(float);

extern "C" {
Range *FUN_00175fd4(Range *);
void FUN_00175fec(Range *, int);
void FUN_0017602c(Range *, const float *low, const float *high, const float *close);
void FUN_00176064(Range *, const float *value, const float *wanted, const int *sign);
}

/* An interval that is halved until it is narrow enough. */
struct Range {
    float low;              /* 0x00 */
    float high;             /* 0x04 */
    float middle;           /* 0x08 */
    float close;            /* 0x0c */

    Range() { FUN_00175fd4(this); }
    ~Range() { FUN_00175fec(this, -1); }
    void Set(const float &a, const float &b, const float &c) { FUN_0017602c(this, &a, &b, &c); }
    void Halve(const float &value, const float &wanted, const int &sign) { FUN_00176064(this, &value, &wanted, &sign); }
    unsigned char IsClose() const { return fabsf(low - high) <= close; }
};

struct FrameCamera {
    Vec4 back;              /* 0x00: the point further away */
    Vec4 front;             /* 0x10: the point near the camera */
    Vec4 eye;               /* 0x20 */
    Vec4 target;            /* 0x30 */
    float height;           /* 0x40 */
    float backX;            /* 0x44: places in the view */
    float backY;            /* 0x48 */
    float frontX;           /* 0x4c */
    float frontY;           /* 0x50 */
    float viewAngle;        /* 0x54 */
};

extern "C" {
float AngleDifference(float a, float b);
float Heading(const Vec4 &from, const Vec4 &to);
float Elevation(const Vec4 &from, const Vec4 &to);
Vec4 RotateYaw(const Vec4 &, const float &yaw);
Vec4 RotateYawPitch(const Vec4 &, const float &yaw, const float &pitch);
void Vec4Add(Vec4 *out, const Vec4 *a, const Vec4 *b);
void Vec4Sub(Vec4 *out, const Vec4 *a, const Vec4 *b);
void Vec4Scale(Vec4 *out, const Vec4 *v, float s);
void Vec4Normalize(Vec4 *out, const Vec4 *v);
extern float PITCH_PART;    /* 0.21 */
extern float YAW_PART;      /* 0.5 */
extern const float YAW_NONE, YAW_CLOSE, YAW_LOW, YAW_HIGH, YAW_LOW_LEFT, YAW_HIGH_LEFT;
extern const float DISTANCE_HIGH, DISTANCE_LOW, DISTANCE_CLOSE;
extern const int YAW_SIGN, DISTANCE_SIGN;
}

#define DEGREE 0.0174532925f
#define YAW_SCALE 1.8f

inline float ToRadians(float degrees) { return DEGREE * degrees; }

/* The angle that belongs to a part of the view. */
inline float ViewPart(float view, float part, float weight)
{
    float limit = ToRadians(view * part);
    return limit * weight;
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    Vec4Add(&r, &a, &b);
    return r;
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    Vec4Sub(&r, &a, &b);
    return r;
}

inline Vec4 Vec4::operator*(float s) const
{
    Vec4 r;
    Vec4Scale(&r, this, s);
    return r;
}

inline Vec4 Vec4::Normalized() const
{
    Vec4 r;
    Vec4Normalize(&r, this);
    r.w = 0.0f;
    return r;
}

inline void SetView(FrameCamera *self, const Vec4 &eye, Vec4 target)
{
    self->eye = eye;
    self->target = target;
}

extern "C" void FUN_00173a40(FrameCamera *self)
{
    Range range;
    float yawWanted, pitchWanted, yawBetween, pitch, pitchBetween;
    Vec4 back = self->back;
    Vec4 front = self->front;
    Vec4 eye;

    float backX = self->backX;
    float frontX = self->frontX;
    float backY = self->backY;
    float frontY = self->frontY;
    float yawPart = YAW_SCALE * YAW_PART;
    float drop;
    float distance = 1.0f;
    float pitchPart = PITCH_PART;
    yawWanted = ViewPart(self->viewAngle, yawPart, fabsf(backX - frontX));
    pitchWanted = ViewPart(self->viewAngle, pitchPart, fabsf(backY - frontY));
    float middle = 5.0f;
    drop = -self->height;
    eye = front + Vec4(0.0f, drop, 0.0f, 0.0f)
        + RotateYaw(front + Vec4(0.0f, drop, 0.0f, 0.0f) - back, YAW_NONE).Normalized() * distance;
    yawBetween = AngleDifference(Heading(eye, back), Heading(eye, front));
    if (backX >= frontX)
        range.Set(YAW_LOW, YAW_HIGH, YAW_CLOSE);
    else
        range.Set(YAW_LOW_LEFT, YAW_HIGH_LEFT, YAW_CLOSE);
    for (;;) {
        if (range.IsClose() != 0)
            break;
        middle = range.middle;
        float yaw = ToRadians(middle);
        eye = front + Vec4(0.0f, drop, 0.0f, 0.0f)
            + RotateYaw((front + Vec4(0.0f, drop, 0.0f, 0.0f) - back).Normalized() * distance, yaw);
        yawBetween = AngleDifference(Heading(eye, back), Heading(eye, front));
        range.Halve(yawBetween, yawWanted, YAW_SIGN);
    }
    middle = ToRadians(middle);
    float yaw1 = middle;
    eye = front + Vec4(0.0f, drop, 0.0f, 0.0f)
        + RotateYaw((front + Vec4(0.0f, drop, 0.0f, 0.0f) - back).Normalized() * distance, yaw1);
    pitch = 5.0f;
    pitchBetween = AngleDifference(Elevation(eye, back), Elevation(eye, front));
    pitch = -pitchBetween / 2.0f;
    float yaw2 = middle;
    eye = front + Vec4(0.0f, drop, 0.0f, 0.0f)
        + RotateYawPitch((front + Vec4(0.0f, drop, 0.0f, 0.0f) - back).Normalized() * distance, yaw2, pitch);
    pitchBetween = AngleDifference(Elevation(eye, back), Elevation(eye, front));
    range.Set(DISTANCE_LOW, DISTANCE_HIGH, DISTANCE_CLOSE);
    for (;;) {
        if (range.IsClose() != 0)
            break;
        distance = range.middle;
        float yaw = middle;
        eye = front + Vec4(0.0f, drop, 0.0f, 0.0f)
            + RotateYawPitch((front + Vec4(0.0f, drop, 0.0f, 0.0f) - back).Normalized() * distance, yaw, pitch);
        pitchBetween = AngleDifference(Elevation(eye, back), Elevation(eye, front));
        range.Halve(pitchBetween, pitchWanted, DISTANCE_SIGN);
    }
    SetView(self, eye, eye + RotateYawPitch((front - eye).Normalized(), frontX * ToRadians(self->viewAngle * yawPart),
                                      ViewPart(self->viewAngle, pitchPart, fabsf(frontY))));
}
