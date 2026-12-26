/* HSTMATCH module=hstp_trans_main.prx start=0x00222994 end=0x00222dc4 symbol=FUN_00222994 lang=c++ */
/* Reconstruction by an AI agent: port of ai_shot_target_00213b78.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct RuleState { char pad[69]; unsigned char singles; };
extern RuleState *DAT_003e1e84;
extern const char DAT_003978bc[];
extern const char DAT_00397d38[];
extern const char DAT_003978fc[];
extern "C" void FUN_002164c4(const char *, ...);
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
} __attribute__((aligned(16)));

struct Stats {
    char pad[0x12c];
    float w[4];
    float base;
};
struct Racket {
    char pad[0x5bc];
    int kind;
};
struct Team {
    char pad[0x70];
    Racket *r[2];
};
struct Player {
    char pad[0x144];
    unsigned side;
    char pad148[0x580 - 0x148];
    Vec4 pos;
    char pad590[0x10];
    float scale5a0;
    float pad5a4;
    float scale5a8;
    char pad5ac[0x7fc - 0x5ac];
    unsigned char hold;
    char pad7fd[0x86a - 0x7fd];
    unsigned char f86a;
    unsigned char f86b;
    unsigned char f86c;
    char pad86d[3];
    float off870;
};

extern "C" {
extern float DAT_002cfcb8;
extern float DAT_00397d2c;
extern float DAT_00397d30;
extern float DAT_00397d34;
extern Team *DAT_003e19f0;
int FUN_000aae88(Player *, Vec4 *);
int FUN_00222e98(Player *);
Stats *FUN_0022492c(Player *);
Stats *FUN_002248ac(Player *);
unsigned FUN_0001342c(void);
float *FUN_0009575c(int);
float FUN_002234e8(float, float, float, Racket *);
float FUN_00222dc4(Player *);
Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
}

static inline Vec4 Sub(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_0002245c(&r, &a, &b);
    return r;
}

static inline Vec4 Scale(const Vec4 &a, float s)
{
    Vec4 r;
    FUN_000224c0(&r, &a, s);
    return r;
}

static inline float Max(const float &a, const float &b)
{
    return a > b ? a : b;
}

static inline float Rand()
{
    return 4.656613e-10f * (float)(int)(FUN_0001342c() & ~0x7ff);
}

extern "C" Vec4 FUN_00222994(Player *p)
{
    if (!(DAT_003e1e84->singles)) { FUN_002164c4(DAT_003978bc, DAT_00397d38, DAT_003978fc, 5120); for (;;) {} }
    Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    v.z = p->pos.z;
    if (!FUN_000aae88(p, &p->pos)) {
        if (p->hold || FUN_00222e98(p)) {
            p->hold = 1;
            v.z = DAT_002cfcb8;
        }
    } else {
        p->hold = 0;
    }
    if (p->hold) {
        p->f86a = 1;
    } else {
        float s = FUN_0022492c(p)->base + FUN_002248ac(p)->base;
        float t = Max(DAT_00397d2c, s);
        if (Rand() < 0.01f * t)
            v.z = -11.8871994f;
        float total = 0.0f;
        int i;
        for (i = 0; i < 4; i++) {
            float a = FUN_0022492c(p)->w[i] + FUN_002248ac(p)->w[i];
            float m = Max(DAT_00397d30, a);
            total += m;
        }
        int j;
        float r = Rand();
        for (j = 0; j < 3; j++) {
            float a = FUN_0022492c(p)->w[j] + FUN_002248ac(p)->w[j];
            float m = Max(DAT_00397d34, a);
            r -= m / total;
            if (r < 0.0f)
                break;
        }
        switch (j) {
        case 0:
            v.x = p->pos.x;
            break;
        case 1:
            v.x = p->scale5a0 * *FUN_0009575c(DAT_003e19f0->r[p->side ^ 1]->kind);
            p->f86b = 1;
            break;
        case 2:
            v.x = 0.0f;
            break;
        case 3:
            v.x = p->scale5a0 * FUN_002234e8(0.0f, v.z * p->scale5a8, 0.0f, DAT_003e19f0->r[p->side ^ 1]);
            p->f86c = 1;
            break;
        }
    }
    v.x += p->off870;
    Vec4 d = Sub(v, p->pos);
    d.y = 0.0f;
    FUN_00022540(&d, &d);
    d.w = 0.0f;
    float w = FUN_00222dc4(p);
    float k = -w + (w + w) * 4.656613e-10f * (float)(int)(FUN_0001342c() & ~0x7ff);
    Vec4 e = Scale(d, k);
    FUN_00022440(&v, &v, &e);
    return v;
}
