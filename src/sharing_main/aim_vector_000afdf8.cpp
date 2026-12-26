/* HSTMATCH module=hstp_trans_main.prx start=0x000afdf8 end=0x000b01ac symbol=FUN_000afdf8 lang=c++ */
/* Reconstruction by an AI agent: port of aim_vector_000ad2f0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Stats {
    char pad[0x18];
    float f18;
    float f1c;
    float f20;
};

struct Obj {
    char pad0[0x580];
    float f580;
    float f584;
    float f588;
    char pad58c[0x5a0 - 0x58c];
    Vec4 m5a0;
};

struct Cfg {
    char pad[0x45];
    unsigned char f45;
};

struct Cam {
    char pad[0x110];
    float f110;
};

struct View {
    char pad[0x88];
    Cam *cam;
};

extern Cfg *DAT_003e1e84;
extern View *DAT_003e19f0;
extern float DAT_003ea4cc;
extern float DAT_003ea4c8;
extern float DAT_003ea4b4;
extern float DAT_003ea4bc;
extern float DAT_003ea5e0;
extern float DAT_003ea5e4;
extern float DAT_003ea5e8;
extern float DAT_003ea5ec;
extern float DAT_003ea5f0;
extern unsigned char DAT_003ea644;

extern "C" {
int FUN_000b01ac(Obj *, int);
Stats *FUN_000b6e80(Obj *);
void FUN_00097e3c(...);
extern const char DAT_0037a6cc[], DAT_0037a8b8[], DAT_0037a704[];
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
}

static inline const float &Min(const float &a, const float &b) { return b < a ? b : a; }
static inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }
static inline float Clamp(float v, float lo, float hi) { return v < lo ? lo : (!(v > hi) ? v : hi); }

extern "C" float fabsf(float);

extern "C" Vec4 FUN_000afdf8(Obj *o, int mode, float x, float y)
{
    float lim;
    float t;
    Vec4 r(0.0f, 0.0f, 0.0f, 0.0f);
    float k;
    switch (FUN_000b01ac(o, mode)) {
    default:
        FUN_00097e3c(DAT_0037a6cc, DAT_0037a8b8, DAT_0037a704, 9964);
        for (;;) {}
    case 0:
        k = FUN_000b6e80(o)->f18 * 0.01f;
        break;
    case 1:
        k = FUN_000b6e80(o)->f1c * 0.01f;
        break;
    case 2:
        k = FUN_000b6e80(o)->f20 * 0.01f;
        break;
    }
    lim = DAT_003ea4cc * 0.01f;
    if ((DAT_003e1e84->f45 != 0) ^ 1) {
        float e = DAT_003ea4c8 * 0.01f;
        lim = lim + e;
        k = k + e;
    }
    r.x = k * x;
    r.z = DAT_003ea4b4 * 0.01f + DAT_003ea4bc * 0.01f * y;
    r.y = -DAT_003e19f0->cam->f110;
    r.w = 1.0f;
    float v = o->f580;
    float d = DAT_003ea5e0 * v;
    float add = DAT_003ea5ec * (o->f588 + DAT_003ea5f0 * 0.01f);
    if (DAT_003ea644 != 0) {
        if (DAT_003ea4cc != 0.0f) {
            if (x == 0.0f) {
                t = r.x + d;
                if (t > 0.0f)
                    t = Min(t, lim);
                else
                    t = Max(t, -lim);
                d = t - r.x;
            } else {
                float m = lim - k;
                if (x * v >= 0.0f)
                    d *= DAT_003ea5e4;
                else
                    d *= DAT_003ea5e8;
                d = Clamp(d, -m, m);
            }
        } else if (x != 0.0f && k != 0.0f) {
            if (x * v >= 0.0f) {
                d *= DAT_003ea5e4;
                if (fabsf(r.x + d) < fabsf(v))
                    d = v - r.x;
            } else {
                d *= DAT_003ea5e8;
            }
        }
    }
    r.x += d;
    r.z += add;
    FUN_00022478(&r, &r, &o->m5a0);
    return r;
}
