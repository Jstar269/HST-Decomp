/* HSTMATCH module=EBOOT.BIN start=0x001672a4 end=0x001677b4 symbol=FUN_001672a4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Keeps a camera that looks at a target from a distance inside its view: when the yaw or the pitch is further from the
   wanted angle than a part of the angle of view, it is set to that limit and the eye is moved to the new direction. */
struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

#define CameraUpdateAngles FUN_00166c28
#define CameraUpdateTarget FUN_00166ec0
#define AngleDifference FUN_0016aafc
#define DirectionFromAngles FUN_0016a234
#define Vec4Add FUN_00022418
#define PITCH_PART DAT_002e0400
#define YAW_PART DAT_002e0404

#define DEGREE 0.0174532925f

enum TurnSide { TURN_NONE, TURN_RIGHT, TURN_LEFT };

struct OrbitCamera {
    Vec4 target;            /* 0x00 */
    char pad10[0x30 - 0x10];
    float viewAngle;        /* 0x30 */
    float pitchScale;       /* 0x34 */
    float yawScale;         /* 0x38 */
    char pad3c[0x64 - 0x3c];
    bool limitUp;           /* 0x64 */
    bool limitDown;         /* 0x65 */
    char pad66[0x80 - 0x66];
    Vec4 eye;               /* 0x80 */
    float yaw;              /* 0x90 */
    float pitch;            /* 0x94 */
    float wantedYaw;        /* 0x98 */
    float wantedPitch;      /* 0x9c */
    float radius;           /* 0xa0 */
    int turnSide;           /* 0xa4 */
};

extern "C" {
void CameraUpdateAngles(OrbitCamera *);
void CameraUpdateTarget(OrbitCamera *);
float AngleDifference(float a, float b);
void DirectionFromAngles(Vec4 *out, float *radius, float *yaw, float *pitch);
void Vec4Add(Vec4 *out, const Vec4 *a, const Vec4 *b);
extern float PITCH_PART;    /* 0.21 */
extern float YAW_PART;      /* 0.5 */
}

inline float ToRadians(float degrees) { return DEGREE * degrees; }

/* The angle between the middle of the view and the limit. */
inline float ViewLimit(float part, float scale, float view) { return scale * ToRadians(view * part); }

inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    Vec4Add(&r, &a, &b);
    return r;
}

/* Puts the eye at the radius from the target, in the direction of the two angles. */
inline void MoveEye(OrbitCamera *self)
{
    Vec4 direction;
    DirectionFromAngles(&direction, &self->radius, &self->yaw, &self->pitch);
    self->eye = self->target + direction;
    CameraUpdateAngles(self);
}

/* Small step that tells on which side of the wanted angle the camera is. */
#define STEP (0.001f * DEGREE)

inline bool IsPastRight(OrbitCamera *self)
{
    float view, scale, angle, wanted, part;
    wanted = self->wantedYaw;
    angle = self->yaw;
    part = YAW_PART;
    scale = self->yawScale;
    view = self->viewAngle;
    float difference = AngleDifference(angle, wanted);
    if (difference > ViewLimit(part, scale, view)
        && (self->turnSide == TURN_RIGHT
            || (self->turnSide == TURN_NONE
                && AngleDifference(angle, wanted + STEP) < AngleDifference(angle, wanted))))
        return true;
    return false;
}

inline bool IsPastLeft(OrbitCamera *self)
{
    float view, scale, angle, wanted, part;
    wanted = self->wantedYaw;
    angle = self->yaw;
    part = YAW_PART;
    scale = self->yawScale;
    view = self->viewAngle;
    float difference = AngleDifference(angle, wanted);
    if (difference > ViewLimit(part, scale, view)
        && (self->turnSide == TURN_LEFT
            || (self->turnSide == TURN_NONE
                && AngleDifference(angle, wanted + STEP) > AngleDifference(angle, wanted))))
        return true;
    return false;
}

inline bool IsPastUp(OrbitCamera *self)
{
    float view, scale, angle, wanted, part;
    wanted = self->wantedPitch;
    angle = self->pitch;
    part = PITCH_PART;
    scale = self->pitchScale;
    view = self->viewAngle;
    float difference = AngleDifference(angle, wanted);
    if (difference > ViewLimit(part, scale, view)
        && AngleDifference(angle, wanted - STEP) > AngleDifference(angle, wanted))
        return true;
    return false;
}

inline bool IsPastDown(OrbitCamera *self)
{
    float view, scale, angle, wanted, part;
    wanted = self->wantedPitch;
    angle = self->pitch;
    part = PITCH_PART;
    scale = self->pitchScale;
    view = self->viewAngle;
    float difference = AngleDifference(angle, wanted);
    if (difference > ViewLimit(part, scale, view)
        && AngleDifference(angle, wanted + STEP) > AngleDifference(angle, wanted))
        return true;
    return false;
}

extern "C" void FUN_001672a4(OrbitCamera *self)
{
    CameraUpdateAngles(self);
    CameraUpdateTarget(self);
    if (IsPastRight(self)) {
        self->yaw = self->wantedYaw + ToRadians(self->yawScale * (self->viewAngle * YAW_PART));
        MoveEye(self);
    } else if (IsPastLeft(self)) {
        self->yaw = self->wantedYaw - ToRadians(self->yawScale * (self->viewAngle * YAW_PART));
        MoveEye(self);
    }
    if (IsPastUp(self) && self->limitUp) {
        self->pitch = self->wantedPitch + ToRadians(self->pitchScale * (self->viewAngle * PITCH_PART));
        MoveEye(self);
    } else if (IsPastDown(self) && self->limitDown) {
        self->pitch = self->wantedPitch - ToRadians(self->pitchScale * (self->viewAngle * PITCH_PART));
        MoveEye(self);
    }
}
