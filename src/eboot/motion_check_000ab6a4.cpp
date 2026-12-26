/* HSTMATCH module=EBOOT.BIN start=0x000ab6a4 end=0x000ab9c4 symbol=FUN_000ab6a4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Asks every stroke check that fits the stroke kind; the ball must also come down (negative y at +4 of the first vector). */
struct Vec4 {
    float x, y, z, w;
};

struct Ctx {
    char pad0[0x24];
    float f24;
    char pad28[4];
    float f2c;
    char pad30[0x3c - 0x30];
    float f3c;
};

struct Obj {
    char pad[0x440];
    int f440;
};

extern "C" {
int FUN_000a8880(Obj *, const Vec4 *, const Vec4 *, int, int);
int FUN_000a902c(Obj *, const Vec4 *, const Vec4 *, int);
int FUN_000a938c(Obj *, const Vec4 *, const Vec4 *, int);
int FUN_000a975c(Obj *, const Vec4 *, const Vec4 *, int, int);
int FUN_000aa800(Obj *, const Vec4 *, const Vec4 *, int, int, int);
int FUN_000a9f90(Obj *, const Vec4 *, const Vec4 *, int, int, int);
int FUN_000aaae4(Obj *, const Vec4 *, const Vec4 *, int, int, int, unsigned char *);
int FUN_000ab458(Obj *, const Vec4 *, const Vec4 *, int);
void FUN_00022434(Vec4 *dst, const Vec4 *a, const Vec4 *b);
Ctx *FUN_000b3c68(Obj *);
float FUN_0016442c(void *, int);
float fabsf(float);
}

static inline bool check_range(float y, float lim)
{
    if (y > lim && y < 0.0f) return true;
    return false;
}

static inline bool LowBand(Obj *self, float y)
{
    if (y > -(FUN_000b3c68(self)->f3c * 0.01f) && !check_range(y, -(FUN_000b3c68(self)->f24 * 0.01f)) && y < 0.0f) return true;
    return false;
}

static inline bool LowReach(Obj *self, const Vec4 *a, const Vec4 *b)
{
    Vec4 pos;
    FUN_00022434(&pos, a, b);
    float w, x, y;
    x = pos.x;
    y = pos.y;
    w = FUN_0016442c(FUN_000b3c68(self), self->f440) * 0.01f;
    float reach = (1.0f - w) * (FUN_000b3c68(self)->f2c * 0.01f);
    bool in = fabsf(x) < reach;
    if (in && LowBand(self, y)) return true;
    return false;
}

extern "C" int FUN_000ab6a4(Obj *self, const Vec4 *a, const Vec4 *b, int flag, int p5, int p6, int kind)
{
    if ((FUN_000a8880(self, a, b, flag, p5) || FUN_000a902c(self, a, b, flag)
         || (kind == 3 && FUN_000a938c(self, a, b, flag))
         || (kind == 4 && FUN_000a975c(self, a, b, flag, p5))
         || (kind == 11 && FUN_000aa800(self, a, b, flag, 1, 1))
         || (kind == 11 && FUN_000a9f90(self, a, b, flag, 1, 0))
         || FUN_000aaae4(self, a, b, flag, p5, 1, 0)
         || (kind == 10 && FUN_000ab458(self, a, b, flag))
         || (kind == 2 && LowReach(self, a, b)))
        && a->y < 0.0f) {
        return 1;
    }
    return 0;
}
