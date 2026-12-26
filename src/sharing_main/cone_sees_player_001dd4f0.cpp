/* HSTMATCH module=hstp_trans_main.prx start=0x001dd4f0 end=0x001dd668 symbol=FUN_001dd4f0 lang=c++ */
/* Clone of src/eboot/cone_sees_player_001cee14.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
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
extern const float DAT_00391f34;    /* -1.0f */
extern const float DAT_00391f38;    /* 1.0f */
extern PlayerScene *DAT_003f3450;
float FUN_0000c5d4(float x);
void FUN_0002245c(Vec4 *out, const Vec4 *a, const Vec4 *b);
float FUN_00022500(const Vec4 *a, const Vec4 *b);
void FUN_00022540(Vec4 *out, const Vec4 *a);
}

static inline float Clamp(float v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline Vec4 Sub(const Vec4 &a, const Vec4 &b)
{
    Vec4 out;
    FUN_0002245c(&out, &a, &b);
    return out;
}

static inline void Normalize(Vec4 *to, Vec4 v)
{
    Vec4 out;
    FUN_00022540(&out, &v);
    out.w = 0.0f;
    *to = out;
}

/* Tells whether the other actor stands inside the cone. */
extern "C" bool FUN_001dd4f0(ViewCone *self, Actor *actor)
{
    if (actor->active != 0 && actor->Kind() == KIND_PLAYER && actor != DAT_003f3450 && actor->id < MAX_ID) {
        Vec4 to;
        Normalize(&to, Sub(*actor->Position(), self->origin));
        return FUN_0000c5d4(Clamp(FUN_00022500(&self->direction, &to), DAT_00391f34, DAT_00391f38)) < self->angle;
    }
    return false;
}
