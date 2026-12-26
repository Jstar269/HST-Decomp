/* HSTMATCH module=hstp_trans_main.prx start=0x00095cc8 end=0x000962f4 symbol=FUN_00095cc8 lang=c++ */
/* Reconstruction by an AI agent: port of model_set_draw_00093da4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Draws the shadows of a model set (one long shadow between the feet, or one blob for each of seven bones, projected along the light) and then the visible models. */
#pragma inline_depth(8)

#define MODEL_SLOT_COUNT 6
#define SHADOW_BONE_COUNT 7

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4 operator+(const Vec4 &b) const;
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Model {
    char pad00[0x60];
    Vec4 pos;                   /* 0x60 */
};

struct Shadow {
    int quad;
    void *inner;
};

struct Light;

struct ModelSetView {
    int unk00;
    int bones[SHADOW_BONE_COUNT];   /* 0x04 bones that throw a shadow; 4 and 5 are the feet */
    int unk20;
    Shadow *shadows;                /* 0x24 */
    int shadow_mode;                /* 0x28 negative: none, 0: one shadow for both feet, else one for each bone */
    int unk2c;
    Vec4 ground;                    /* 0x30 point below the model; w negative when unset */
    Vec4 ground_normal;             /* 0x40 */
    Model *model[MODEL_SLOT_COUNT]; /* 0x50 */
    char pad68[0xc];
    signed char hidden;             /* 0x74 one bit for each model slot */
};

extern Light *DAT_003da704;
extern char DAT_003e1a50;
extern Vec4 DAT_002cead0;
extern int DAT_002ceaac[MODEL_SLOT_COUNT];
extern const float DAT_00378d58;
extern const float DAT_00378d5c;
extern const Mat4 DAT_002cc260;

extern "C" {
Mat4 FUN_00055d60(Model *, int);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
float FUN_0000c6f4(float, float);
void FUN_0004d64c(Mat4 *, const Mat4 *, float);
void FUN_0006ff9c(Shadow *, const Mat4 *);
void FUN_0006f80c(float, float, Shadow *);
void FUN_0006f988(Shadow *, float);
void FUN_00070030(Shadow *, Light *);
void FUN_0005d938(Light *, float *, float *, float *, float *);
void FUN_0005d9a4(Light *, int, Vec4 *, Vec4 *);
void FUN_0005ffd8(Model *, Light *);
}

inline Vec4 Vec4::operator+(const Vec4 &b) const { Vec4 r; FUN_00022440(&r, this, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }
inline Vec4 operator/(const Vec4 &a, float s) { return a * (1.0f / s); }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { FUN_00022440(&a, &a, &b); return a; }
inline void Cross(Vec4 &out, const Vec4 &a, const Vec4 &b) { FUN_00022520(&out, &a, &b); out.w = 0.0f; }
inline void Normalize(Vec4 &v) { FUN_00022540(&v, &v); v.w = 0.0f; }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }

static inline Vec4 BonePosition(Model *model, int bone) { return FUN_00055d60(model, bone).r3; }

static inline void SetPosition(Mat4 &m, const Vec4 &p)
{
    m.r3.x = p.x;
    m.r3.y = p.y;
    m.r3.z = p.z;
    m.r3.w = 1.0f;
}

static inline const Vec4 &Position(const Model *model)
{
    if (model)
        return model->pos;
    if (!DAT_003e1a50) {
        DAT_002cead0.x = 0.0f;
        DAT_002cead0.y = 0.0f;
        DAT_002cead0.z = 0.0f;
        DAT_002cead0.w = 1.0f;
        DAT_003e1a50 = 1;
    }
    return DAT_002cead0;
}

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

extern "C" void FUN_00095cc8(ModelSetView *self, Light *light)
{
    if (!light)
        light = DAT_003da704;

    if (self->model[2] && self->shadow_mode >= 0) {
        if (self->shadow_mode == 0) {
            Vec4 left = BonePosition(self->model[2], self->bones[4]);
            Vec4 right = BonePosition(self->model[2], self->bones[5]);
            float y = self->ground.w >= 0.0f ? self->ground.y : Position(self->model[2]).y - 0.035f;
            left.y = y;
            right.y = y;
            Mat4 m;
            Vec4 across = left - right;
            FUN_0004d64c(&m, &DAT_002cc260, 1.5707964f + FUN_0000c6f4(across.x, across.z));
            m.r1 = self->ground_normal;
            Normalize(m.r1);
            FUN_00022520(&m.r0, &m.r1, &m.r2);
            Normalize(m.r0);
            FUN_00022520(&m.r2, &m.r0, &m.r1);
            m.r3 = m.r3;
            SetPosition(m, self->ground.w >= 0.0f ? self->ground : (left + right) * 0.5f);
            FUN_0006ff9c(self->shadows, &m);
            FUN_0006f80c(0.39999998f + Length(left - m.r3), 0.9f, self->shadows);
            float r, g, b;
            FUN_0005d938(light, &r, &g, &b, 0);
            FUN_0006f988(self->shadows, Clamp(1.0f - (b + (r + g)) / 3.0f, DAT_00378d58, DAT_00378d5c));
            FUN_00070030(self->shadows, light);
        } else {
            Vec4 dir;
            FUN_0005d9a4(light, 0, &dir, 0);
            Normalize(dir);
            if (0.0f == dir.y)
                dir.y = 0.001f;
            Mat4 m = DAT_002cc260;
            for (unsigned i = 0; i < SHADOW_BONE_COUNT; i++) {
                m.r3 = FUN_00055d60(self->model[2], self->bones[i]).r3;
                m.r3 += dir * -m.r3.y / dir.y;
                m.r3.y = 0.0f;
                FUN_0006ff9c(&self->shadows[i], &m);
                FUN_00070030(&self->shadows[i], light);
            }
        }
    }

    for (unsigned i = 0; i < MODEL_SLOT_COUNT; i++) {
        int slot = DAT_002ceaac[i];
        if (!(self->hidden & (1 << slot)) && self->model[slot])
            FUN_0005ffd8(self->model[slot], light);
    }
}
