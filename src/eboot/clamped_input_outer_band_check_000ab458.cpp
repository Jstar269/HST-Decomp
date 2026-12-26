/* HSTMATCH module=EBOOT.BIN start=0x000ab458 end=0x000ab6a4 symbol=FUN_000ab458 lang=c++ */
/* Reconstruction by an AI agent: port of clamped_input_band_check_000aa800.cpp from the same module, checked against the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; MATCH-PENDING matching idiom: the vector type is `#pragma pack(1)` with its y/z/w tail in a sub-struct, which reproduces the lwc1/swc1 for x plus the byte copy of the tail; names and types await human review. */
/* Reads a vector (FUN_00022434), clamps x to the side-dependent bound DAT_002d46a4 / DAT_002d46a8, and asks
   FUN_000ab044 about it; if that passes, returns 1 when y lies above -(0.01 * ctx->unk3c) and below zero but
   outside the inner band above -(0.01 * ctx->unk24). */
#pragma pack(1)
struct VecTail { float y, z, w; };
struct Vec4 {
    float x;
    VecTail t;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), t(o.t) {}
};
#pragma pack()

struct Limits {
    char pad0[0x24];
    float unk24;
    char pad1[0x14];
    float unk3c;
};
struct Unit {
    char pad[0x150];
    int unk150;
};

extern "C" {
extern const float DAT_002d46a4;
extern const float DAT_002d46a8;
void FUN_00022434(Vec4 *dst);
int FUN_000ab044(Unit *self, Vec4 *v);
Limits *FUN_000b3c68(Unit *self);
}

template <typename T>
static inline const T &max(const T &a, const T &b) { return (a < b) ? b : a; }
template <typename T>
static inline const T &min(const T &a, const T &b) { return (b < a) ? b : a; }

static inline Vec4 GetClampedInput(Unit *self, unsigned char side)
{
    Vec4 r;
    Vec4 raw;
    FUN_00022434(&raw);
    r = raw;
    if (side == (self->unk150 == 0)) {
        r.x = max(DAT_002d46a4, r.x);
    } else {
        r.x = min(DAT_002d46a8, r.x);
    }
    return r;
}

static inline bool InInnerBand(Unit *self, Vec4 *v)
{
    float lim = -(FUN_000b3c68(self)->unk24 * 0.01f);
    bool b;
    if (v->t.y > lim && v->t.y < 0.0f) {
        b = true;
    } else {
        b = false;
    }
    return b;
}

static inline bool InOuterBand(Unit *self, Vec4 *v)
{
    float lim = -(FUN_000b3c68(self)->unk3c * 0.01f);
    if (v->t.y > lim) {
        if (!InInnerBand(self, v) && v->t.y < 0.0f) {
            return true;
        }
    }
    return false;
}

extern "C" int FUN_000ab458(Unit *self, int a1, int a2, unsigned char side)
{
    Vec4 v = GetClampedInput(self, side);
    if (FUN_000ab044(self, &v) != 0) {
        bool r;
        if (!InInnerBand(self, &v) && InOuterBand(self, &v)) {
            r = true;
        } else {
            r = false;
        }
        if (r) {
            return 1;
        }
    }
    return 0;
}
