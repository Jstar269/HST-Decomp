/* HSTMATCH module=hstp_trans_main.prx start=0x000ade4c end=0x000ae098 symbol=FUN_000ade4c lang=c++ */
/* Clone of src/eboot/clamped_input_outer_band_check_000ab458.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6); MATCH-PENDING matching idiom: the vector type is `#pragma pack(1)` with its y/z/w tail in a sub-struct, which reproduces the lwc1/swc1 for x plus the byte copy of the tail; exact match verified; names and types await human review. */
/* Reads a vector (FUN_0002245c), clamps x to the side-dependent bound DAT_0037acac / DAT_0037acb0, and asks
   FUN_000ada38 about it; if that passes, returns 1 when y lies above -(0.01 * ctx->unk3c) and below zero but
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
extern const float DAT_0037acac;
extern const float DAT_0037acb0;
void FUN_0002245c(Vec4 *dst);
int FUN_000ada38(Unit *self, Vec4 *v);
Limits *FUN_000b6e80(Unit *self);
}

template <typename T>
static inline const T &max(const T &a, const T &b) { return (a < b) ? b : a; }
template <typename T>
static inline const T &min(const T &a, const T &b) { return (b < a) ? b : a; }

static inline Vec4 GetClampedInput(Unit *self, unsigned char side)
{
    Vec4 r;
    Vec4 raw;
    FUN_0002245c(&raw);
    r = raw;
    if (side == (self->unk150 == 0)) {
        r.x = max(DAT_0037acac, r.x);
    } else {
        r.x = min(DAT_0037acb0, r.x);
    }
    return r;
}

static inline bool InInnerBand(Unit *self, Vec4 *v)
{
    float lim = -(FUN_000b6e80(self)->unk24 * 0.01f);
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
    float lim = -(FUN_000b6e80(self)->unk3c * 0.01f);
    if (v->t.y > lim) {
        if (!InInnerBand(self, v) && v->t.y < 0.0f) {
            return true;
        }
    }
    return false;
}

extern "C" int FUN_000ade4c(Unit *self, int a1, int a2, unsigned char side)
{
    Vec4 v = GetClampedInput(self, side);
    if (FUN_000ada38(self, &v) != 0) {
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
