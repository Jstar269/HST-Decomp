/* HSTMATCH module=hstp_trans_main.prx start=0x0021fc9c end=0x0021fecc symbol=FUN_0021fc9c lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/random_spread_00210f9c.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the roll against the stats is an inline predicate, so the function is one if/else without a goto; exact match verified; names and types await human review. */
// Base width 4.1148 / 5.4864 (13.5 ft / 18 ft in metres) picked by the DAT_003e1e84 +0x45 flag.
// With p != 0 a random roll against max(DAT_00397cdc, sum of the two +0xa4 stats) * 0.01 returns
// width * p directly; otherwise the width is reduced by max(bound, short stat sum) * 0.01 (stats
// +0xaa when FUN_000aae88(s, s + 0x580) is set, +0xa8 otherwise), scaled by 2/3 and returned as
// p * w plus a random offset in [-w/2, w/2].
struct Cfg { char pad[0x45]; unsigned char f45; };
struct Stat { char pad[0xa4]; float fa4; short fa8; short faa; };
struct Plr {
    char pad[0x580];
    char f580[4];
};

extern "C" {
extern Cfg *DAT_003e1e84;
extern float DAT_00397cdc;
extern float DAT_00397ce0;
extern float DAT_00397ce4;
unsigned int FUN_0001342c(void);
int FUN_000aae88(Plr *, char *);
Stat *FUN_002248ac(Plr *);
Stat *FUN_0022492c(Plr *);
}

static inline float Max(const float &a, const float &b)
{
    return a > b ? a : b;
}

static inline float MaxI(const float &a, int b)
{
    return a > (float)b ? a : (float)b;
}

static inline float Rand01(void)
{
    return (float)(int)(FUN_0001342c() & 0xfffff800) * 4.656613e-10f;
}

static inline float RandRange(float lo, float hi)
{
    return lo + (hi - lo) * 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800);
}

/* A roll against the summed stats, but at least the base chance. */
static inline bool RollAgainstStats(Plr *s)
{
    float chance = Max(DAT_00397cdc, FUN_0022492c(s)->fa4 + FUN_002248ac(s)->fa4);
    return Rand01() < chance * 0.01f;
}

extern "C" float FUN_0021fc9c(Plr *s, float p)
{
    float w = DAT_003e1e84->f45 != 0 ? 4.1148f : 5.4863997f;
    if (p != 0.0f && RollAgainstStats(s)) {
        w *= p;
    } else {
        float m;
        if (FUN_000aae88(s, s->f580) != 0)
            m = MaxI(DAT_00397ce0, FUN_0022492c(s)->faa + FUN_002248ac(s)->faa);
        else
            m = MaxI(DAT_00397ce4, FUN_0022492c(s)->fa8 + FUN_002248ac(s)->fa8);
        w -= m * 0.01f;
        w *= 0.6666667f;
        w = p * w + RandRange(-w * 0.5f, w * 0.5f);
    }
    return w;
}
