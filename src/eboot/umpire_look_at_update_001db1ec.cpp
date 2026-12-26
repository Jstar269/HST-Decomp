/* HSTMATCH module=EBOOT.BIN start=0x001db1ec end=0x001db7f0 symbol=FUN_001db1ec lang=c++ */
/* Reconstruction by an AI agent: port of umpire_look_at_update_001e9328.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Umpire.cpp (release build, asserts compiled out): while a look target is set, turn the umpire's two look angles toward it as seen from the
   neck node, then blend the head node's own angles toward them and rebuild the head matrix keeping its row scales. */

#define HST_ASSERT(cond, text, line) ((void)0)

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct Vec2 { float x, y; };

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Mat4 &o)
    {
        r0.x = o.r0.x; r0.y = o.r0.y; r0.z = o.r0.z; r0.w = o.r0.w;
        r1.x = o.r1.x; r1.y = o.r1.y; r1.z = o.r1.z; r1.w = o.r1.w;
        r2.x = o.r2.x; r2.y = o.r2.y; r2.z = o.r2.z; r2.w = o.r2.w;
        r3.x = o.r3.x; r3.y = o.r3.y; r3.z = o.r3.z; r3.w = o.r3.w;
    }
};

struct Obj {
    char pad0[0x8c];
    void *skel;                 /* 0x8c */
    char pad90[0x160 - 0x90];
    Mat4 *bones;                /* 0x160 */
};

struct Umpire {
    char pad00[0x3c];
    Obj *model;                 /* 0x3c */
    char pad40[4];
    int neckIndex;              /* 0x44 */
    int headIndex;              /* 0x48 */
    char pad4c[0xd0 - 0x4c];
    Vec4 target;                /* 0xd0, w = blend state */
    Vec2 ang;                   /* 0xe0 */
    float t;                    /* 0xe8 */
    float fixedPitch;           /* 0xec, replaces the pitch when it is not zero */
};

extern "C" {
float fabsf(float);
float FUN_0000bc34(float);      /* cosf */
float FUN_0000bf34(float);      /* sinf */
float FUN_0000c6dc(float, float);       /* atan2f */
void FUN_00055240(Mat4 *out, Obj *o, int idx);
Mat4 FUN_0004d268(const Mat4 &m);
Vec4 *FUN_00022548(Vec4 *out, const Mat4 *m, const Vec4 *v);
void FUN_001db05c(Mat4 *out, Umpire *u, const Vec2 *ang);
float FUN_000224d8(const Vec4 *a, const Vec4 *b);
float FUN_00022e44(float x);
Vec4 *FUN_00022498(Vec4 *out, const Vec4 *v, float s);
void FUN_0005922c(Obj *o);
}

extern float DAT_002eadac;
extern float DAT_002eadb0;
extern float DAT_002eadb4[2][2];
extern float DAT_002eadc4[2];
extern float DAT_002eadcc[2];

template <class T> inline const T &Max(const T &a, const T &b) { return (a < b) ? b : a; }
template <class T> inline const T &Min(const T &a, const T &b) { return (b < a) ? b : a; }

inline float Clamp(const float &v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline float Lerp(float a, float b, float t) { return a + t * (b - a); }
inline int Sign(const float &v) { return v < 0.0f ? -1 : 1; }

inline float Length(const Vec4 &v) { return FUN_00022e44(FUN_000224d8(&v, &v)); }

inline Vec4 Scale(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_00022498(&r, &v, s);
    return r;
}

/* Yaw and pitch of a direction. */
inline void AnglesOf(Vec2 *ang, const Vec4 &dir)
{
    ang->x = FUN_0000c6dc(dir.x, dir.z);
    ang->y = FUN_0000c6dc(dir.y, dir.x * FUN_0000bf34(ang->x) + dir.z * FUN_0000bc34(ang->x));
}

extern "C" void FUN_001db1ec(Umpire *self)
{
    Vec2 ang;
    Vec2 cur;

    if (self->target.w == 0.0f)
        return;
    Obj *obj = self->model;
    if (obj == 0 || obj->skel == 0)
        return;
    int node = self->headIndex;
    HST_ASSERT(node >= 0, "headIndex >= 0", 321);
    int parent = self->neckIndex;
    HST_ASSERT(parent >= 0, "neckIndex >= 0", 323);
    if (self->target.w == -1.0f) {
        self->t = Max(DAT_002eadac, self->t - 0.5f);
        if (self->t <= 0.0f)
            self->target.w = 0.0f;
    } else {
        self->t = Min(DAT_002eadb0, self->t + 1.0f);
        Mat4 pm;
        FUN_00055240(&pm, obj, parent);
        Mat4 inv = FUN_0004d268(pm);
        Vec4 dir;
        FUN_00022548(&dir, &inv, &self->target);
        AnglesOf(&ang, dir);
        for (int i = 0; i < 2; i++) {
            (&ang.x)[i] *= 0.7f;
            if (fabsf((&ang.x)[i]) < DAT_002eadc4[i]) {
                (&ang.x)[i] = Clamp((&ang.x)[i], DAT_002eadb4[i][0], DAT_002eadb4[i][1]);
                float s = Sign((&ang.x)[i] - (&self->ang.x)[i]);
                (&self->ang.x)[i] += s * DAT_002eadcc[i];
                if (s > 0.0f)
                    (&self->ang.x)[i] = (&self->ang.x)[i] > (&ang.x)[i] ? (&ang.x)[i] : (&self->ang.x)[i];
                else
                    (&self->ang.x)[i] = (&self->ang.x)[i] < (&ang.x)[i] ? (&ang.x)[i] : (&self->ang.x)[i];
            } else {
                float s = Sign((&self->ang.x)[i]);
                (&self->ang.x)[i] = Clamp((&self->ang.x)[i] + s * DAT_002eadcc[i], DAT_002eadb4[i][0], DAT_002eadb4[i][1]);
            }
        }
    }
    Mat4 m = obj->bones[node];
    AnglesOf(&cur, m.r2);
    cur.x = Lerp(cur.x, self->ang.x, self->t);
    cur.y = Lerp(cur.y, self->ang.y, self->t);
    if (self->fixedPitch != 0.0f)
        cur.y = self->fixedPitch;
    Mat4 rot;
    FUN_001db05c(&rot, self, &cur);
    float s0 = Length(m.r0);
    float s1 = Length(m.r1);
    float s2 = Length(m.r2);
    m.r0 = Scale(rot.r0, s0);
    m.r1 = Scale(rot.r1, s1);
    m.r2 = Scale(rot.r2, s2);
    obj->bones[node] = m;
    FUN_0005922c(obj);
}
