/* HSTMATCH module=EBOOT.BIN start=0x00093da4 end=0x000943d0 symbol=FUN_00093da4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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

extern Light *DAT_003313c4;
extern char DAT_00338710;
extern Vec4 DAT_002beb40;
extern int DAT_002beb1c[MODEL_SLOT_COUNT];
extern const float DAT_002d2a94;
extern const float DAT_002d2a98;
extern const Mat4 DAT_002bc410;

extern "C" {
Mat4 FUN_00055240(Model *, int);
Vec4 *FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022498(Vec4 *, const Vec4 *, float);
Vec4 *FUN_000224f8(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022518(Vec4 *, const Vec4 *);
float FUN_000224d8(const Vec4 *, const Vec4 *);
float FUN_00022e44(float);
float FUN_0000c6dc(float, float);
void FUN_0004d2d4(Mat4 *, const Mat4 *, float);
void FUN_0006e7dc(Shadow *, const Mat4 *);
void FUN_0006e110(float, float, Shadow *);
void FUN_0006e28c(Shadow *, float);
void FUN_0006e870(Shadow *, Light *);
void FUN_0005cbac(Light *, float *, float *, float *, float *);
void FUN_0005cc18(Light *, int, Vec4 *, Vec4 *);
void FUN_0005f1e8(Model *, Light *);
}

inline Vec4 Vec4::operator+(const Vec4 &b) const { Vec4 r; FUN_00022418(&r, this, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022434(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_00022498(&r, &a, s); return r; }
inline Vec4 operator/(const Vec4 &a, float s) { return a * (1.0f / s); }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { FUN_00022418(&a, &a, &b); return a; }
inline void Cross(Vec4 &out, const Vec4 &a, const Vec4 &b) { FUN_000224f8(&out, &a, &b); out.w = 0.0f; }
inline void Normalize(Vec4 &v) { FUN_00022518(&v, &v); v.w = 0.0f; }
inline float Length(const Vec4 &v) { return FUN_00022e44(FUN_000224d8(&v, &v)); }

static inline Vec4 BonePosition(Model *model, int bone) { return FUN_00055240(model, bone).r3; }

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
    if (!DAT_00338710) {
        DAT_002beb40.x = 0.0f;
        DAT_002beb40.y = 0.0f;
        DAT_002beb40.z = 0.0f;
        DAT_002beb40.w = 1.0f;
        DAT_00338710 = 1;
    }
    return DAT_002beb40;
}

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

extern "C" void FUN_00093da4(ModelSetView *self, Light *light)
{
    if (!light)
        light = DAT_003313c4;

    if (self->model[2] && self->shadow_mode >= 0) {
        if (self->shadow_mode == 0) {
            Vec4 left = BonePosition(self->model[2], self->bones[4]);
            Vec4 right = BonePosition(self->model[2], self->bones[5]);
            float y = self->ground.w >= 0.0f ? self->ground.y : Position(self->model[2]).y - 0.035f;
            left.y = y;
            right.y = y;
            Mat4 m;
            Vec4 across = left - right;
            FUN_0004d2d4(&m, &DAT_002bc410, 1.5707964f + FUN_0000c6dc(across.x, across.z));
            m.r1 = self->ground_normal;
            Normalize(m.r1);
            FUN_000224f8(&m.r0, &m.r1, &m.r2);
            Normalize(m.r0);
            FUN_000224f8(&m.r2, &m.r0, &m.r1);
            m.r3 = m.r3;
            SetPosition(m, self->ground.w >= 0.0f ? self->ground : (left + right) * 0.5f);
            FUN_0006e7dc(self->shadows, &m);
            FUN_0006e110(0.39999998f + Length(left - m.r3), 0.9f, self->shadows);
            float r, g, b;
            FUN_0005cbac(light, &r, &g, &b, 0);
            FUN_0006e28c(self->shadows, Clamp(1.0f - (b + (r + g)) / 3.0f, DAT_002d2a94, DAT_002d2a98));
            FUN_0006e870(self->shadows, light);
        } else {
            Vec4 dir;
            FUN_0005cc18(light, 0, &dir, 0);
            Normalize(dir);
            if (0.0f == dir.y)
                dir.y = 0.001f;
            Mat4 m = DAT_002bc410;
            for (unsigned i = 0; i < SHADOW_BONE_COUNT; i++) {
                m.r3 = FUN_00055240(self->model[2], self->bones[i]).r3;
                m.r3 += dir * -m.r3.y / dir.y;
                m.r3.y = 0.0f;
                FUN_0006e7dc(&self->shadows[i], &m);
                FUN_0006e870(&self->shadows[i], light);
            }
        }
    }

    for (unsigned i = 0; i < MODEL_SLOT_COUNT; i++) {
        int slot = DAT_002beb1c[i];
        if (!(self->hidden & (1 << slot)) && self->model[slot])
            FUN_0005f1e8(self->model[slot], light);
    }
}
