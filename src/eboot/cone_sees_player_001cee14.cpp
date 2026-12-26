/* HSTMATCH module=EBOOT.BIN start=0x001cee14 end=0x001cef8c symbol=FUN_001cee14 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define KIND_PLAYER 3
#define MAX_ID 1000

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct Actor {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual const Vec4 *Position();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int Kind();
    char pad04[0x34 - 4];
    int id;                 /* 0x34 */
    char pad38[0x54 - 0x38];
    unsigned char active;   /* 0x54 */
};

struct Scene {
    char pad00[0xe0];
};

/* The player's own actor is a base of the scene object. */
struct PlayerScene : Scene, Actor {
};

/* Cone of view. */
struct ViewCone {
    char pad00[0x20];
    Vec4 direction;         /* 0x20 */
    Vec4 origin;            /* 0x30 */
    float angle;            /* 0x40 */
};

extern "C" {
extern const float DAT_002ea2dc;    /* -1.0f */
extern const float DAT_002ea2e0;    /* 1.0f */
extern PlayerScene *DAT_0034a118;
float FUN_0000c5bc(float x);
void FUN_00022434(Vec4 *out, const Vec4 *a, const Vec4 *b);
float FUN_000224d8(const Vec4 *a, const Vec4 *b);
void FUN_00022518(Vec4 *out, const Vec4 *a);
}

static inline float Clamp(float v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline Vec4 Sub(const Vec4 &a, const Vec4 &b)
{
    Vec4 out;
    FUN_00022434(&out, &a, &b);
    return out;
}

static inline void Normalize(Vec4 *to, Vec4 v)
{
    Vec4 out;
    FUN_00022518(&out, &v);
    out.w = 0.0f;
    *to = out;
}

/* Tells whether the other actor stands inside the cone. */
extern "C" bool FUN_001cee14(ViewCone *self, Actor *actor)
{
    if (actor->active != 0 && actor->Kind() == KIND_PLAYER && actor != DAT_0034a118 && actor->id < MAX_ID) {
        Vec4 to;
        Normalize(&to, Sub(*actor->Position(), self->origin));
        return FUN_0000c5bc(Clamp(FUN_000224d8(&self->direction, &to), DAT_002ea2dc, DAT_002ea2e0)) < self->angle;
    }
    return false;
}
