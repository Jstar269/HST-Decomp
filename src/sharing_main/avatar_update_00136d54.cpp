/* HSTMATCH module=hstp_trans_main.prx start=0x00136d54 end=0x0013739c symbol=FUN_00136d54 lang=c++ */
/* Reconstruction by an AI agent: port of avatar_update_0012b8e8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Per-frame update of the avatar: reads the stick, takes the camera's axes, moves, turns within the step limit, places the model, blinks and handles the idle time-out. */
#define MODE_IDLE 0
#define MODE_ROUTE 12
#define MODE_WAIT 13

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r[4]; };

inline Vec4 operator-(const Vec4 &v) { return Vec4(-v.x, -v.y, -v.z, -v.w); }

struct FaceAnim;

struct AvatarBody {
    char pad000[0x50];
    FaceAnim *face;             /* 0x050 */
    char pad054[4];
    void *skel;                 /* 0x058 */
    char pad05c[0xf4];
    float stick_x;              /* 0x150 */
    float stick_y;              /* 0x154 */
    char pad158[0x18];
    Vec4 forward;               /* 0x170 camera axes on the ground */
    Vec4 right;                 /* 0x180 */
    int mode;                   /* 0x190 */
    char pad194[4];
    int motion;                 /* 0x198 */
    char pad19c[0x14];
    Vec4 pos;                   /* 0x1b0 */
    Vec4 prev_pos;              /* 0x1c0 */
    char pad1d0[0x14];
    float yaw;                  /* 0x1e4 */
    float prev_yaw;             /* 0x1e8 */
    char pad1ec[4];
    Vec4 up;                    /* 0x1f0 */
    Vec4 cam_forward;           /* 0x200 */
    Vec4 cam_right;             /* 0x210 */
    unsigned char moving;       /* 0x220 */
    unsigned char was_moving;   /* 0x221 */
    char pad222[0x32];
    unsigned char controlled;   /* 0x254 */
    char pad255[0xe4];
    unsigned char blink_loop;   /* 0x339 */
    char pad33a[2];
    int blink_count;            /* 0x33c */
    int blink_wait;             /* 0x340 */
    char pad344[4];
    int idle_count;             /* 0x348 */
    unsigned char keep_awake;   /* 0x34c */
};

struct CameraAxes {
    char pad00[0xb0];
    Vec4 forward;               /* 0xb0 */
    Vec4 right;                 /* 0xc0 */
};

extern "C" {
extern CameraAxes *DAT_003e48c0;
extern const Mat4 DAT_002cc260;
extern const float DAT_00381434;
extern int DAT_00381468;
extern const int DAT_0038196c;
extern int DAT_00381978;
extern int DAT_0038197c;
float fabsf(float);
int FUN_00137630(int);
int FUN_0013739c(float *, float *, int);
Vec4 *FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_00022500(const Vec4 *, const Vec4 *);
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);
void FUN_00133be0(AvatarBody *);
Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
int FUN_00134c30(AvatarBody *, unsigned char);
void FUN_00134de4(AvatarBody *);
void FUN_00135204(AvatarBody *);
void FUN_0004d644(Mat4 *, const Mat4 *, float);
void FUN_0004d5e8(Mat4 *, const Mat4 *, const Vec4 *);
void FUN_00095358(AvatarBody *, const Mat4 *);
void FUN_00095bec(AvatarBody *);
void FUN_00135b04(AvatarBody *);
void FUN_0005ff00(FaceAnim *, float);
int FUN_0001342c();
void FUN_00135a38(AvatarBody *);
void FUN_00136094(AvatarBody *);
int FUN_0001eb98();
void FUN_001354c4(AvatarBody *, int, int, int);
void FUN_00133034(AvatarBody *);
}

inline Vec4 Cross(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022520(&r, &a, &b); return r; }
inline float LengthSq(const Vec4 &v) { return FUN_00022500(&v, &v); }

inline unsigned Scramble(int seed) { seed = seed * 0x343fd + 0x269ec3; return (seed >> 16) & 0x7fff; }
inline int RandomBetween(const int &lo, const int &hi)
{
    int seed = FUN_0001342c();
    int base = lo;
    float t = 3.0517578e-05f * (float)Scramble(seed);
    t *= (float)(hi - base);
    return (int)((float)base + t);
}
static inline float StepAngle(float to, float from)
{
    const float pi = 3.1415927f;
    const float turn = 2.0f * pi;
    if (from >= 0.0f && to < 0.0f && from - to > pi)
        to += turn;
    else if (from < 0.0f && to >= 0.0f && to - from > pi)
        from += turn;
    float delta = to - from;
    float limit = DAT_00381434;
    if (fabsf(delta) > limit)
        to = from + (delta < 0.0f ? -limit : limit);
    if (to > pi)
        to -= turn;
    return to;
}

static inline void Blink(AvatarBody *self, float value)
{
    if (self->face)
        FUN_0005ff00(self->face, value);
}

extern "C" void FUN_00136d54(AvatarBody *self)
{
    Vec4 step;
    Mat4 m;

    if (FUN_00137630(2)) {
        self->stick_x = 0.0f;
        self->stick_y = 0.0f;
    } else {
        FUN_0013739c(&self->stick_x, &self->stick_y, 1);
    }

    if (self->controlled) {
        if (DAT_003e48c0) {
            self->cam_forward = DAT_003e48c0->forward;
            self->cam_right = DAT_003e48c0->right;
        }
        self->forward = Cross(self->cam_right, self->up);
        if (LengthSq(self->forward) < 1e-5f) {
            self->forward = self->cam_forward;
        } else {
            FUN_00022540(&self->forward, &self->forward);
            self->forward.w = 0.0f;
        }
        self->right = Cross(self->cam_forward, self->up);
        if (LengthSq(self->right) < 1e-5f) {
            self->right = self->cam_right;
        } else {
            FUN_00022540(&self->right, &self->right);
            self->right.w = 0.0f;
            self->right = -self->right;
        }
    }

    FUN_00133be0(self);

    FUN_0002245c(&step, &self->pos, &self->prev_pos);
    unsigned char moved = step.x * step.x + step.z * step.z >= 1e-5f;
    self->yaw = StepAngle(self->yaw, self->prev_yaw);
    self->was_moving = self->moving;
    self->moving = FUN_00134c30(self, moved);

    if (self->controlled && self->mode != MODE_ROUTE)
        FUN_00134de4(self);
    else
        FUN_00135204(self);

    FUN_0004d644(&m, &DAT_002cc260, self->yaw);
    FUN_0004d5e8(&m, &m, &self->pos);
    FUN_00095358(self, &m);
    FUN_00095bec(self);
    FUN_00135b04(self);

    if (self->blink_loop && self->skel && self->motion == 0) {
        if (self->blink_count++ / DAT_00381468 % 2 == 0)
            Blink(self, 6.0f);
        else
            Blink(self, 0.0f);
        if (self->blink_count >= DAT_00381468 * 5 * 5 * 4)
            self->blink_count = 0;
    }
    if (!self->blink_loop && self->motion == 0) {
        int wait = --self->blink_wait;
        if (wait == 0) {
            Blink(self, 1.0f);
        } else if (wait < -2) {
            Blink(self, 0.0f);
            self->blink_wait = RandomBetween(DAT_00381978, DAT_0038197c);
        }
    }

    FUN_00135a38(self);
    FUN_00136094(self);

    if (!FUN_0001eb98() && self->controlled) {
        if (!self->keep_awake) {
            if (++self->idle_count > DAT_0038196c) {
                FUN_001354c4(self, MODE_WAIT, -1, 0);
                self->idle_count = -30;
            }
        } else if (self->mode == MODE_WAIT) {
            FUN_001354c4(self, MODE_IDLE, -1, 0);
            self->idle_count = 0;
        } else {
            self->idle_count = 0;
        }
    }
    self->keep_awake = 0;
    FUN_00133034(self);
}
