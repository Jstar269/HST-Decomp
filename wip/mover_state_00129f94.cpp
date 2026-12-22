/* HSTMATCH module=EBOOT.BIN start=0x00129f94 end=0x0012a254 symbol=FUN_00129f94 lang=c++ */
struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Mover {
    char pad0[0x190];
    int state;              /* 0x190 */
    char pad1[0x1b0 - 0x194];
    Vec4 pos;               /* 0x1b0 */
    Vec4 prev;              /* 0x1c0 */
    char pad2[0x250 - 0x1d0];
    int ticks;              /* 0x250 */
    char pad3[0x320 - 0x254];
    float walkDiv;          /* 0x320 */
    float runDiv;           /* 0x324 */
};

extern float DAT_002da3a0;
extern float DAT_002da3b8;
extern "C" {
void FUN_00022434(Vec4 *out, const Vec4 *a, const Vec4 *b);
float FUN_000224d8(const Vec4 *a, const Vec4 *b);
float FUN_00022e44(float v);
void FUN_0012b2b0(float f, Mover *m, int a, int b);
void FUN_0012b360(Mover *m, int a);
void FUN_0012b3d4(Mover *m, int a);
void FUN_000937a0(float f, Mover *m, int a);
void FUN_00093be0(Mover *m, int a);
}

inline const float &Min(const float &a, const float &b)
{
    return a < b ? a : b;
}

extern "C" void FUN_00129f94(Mover *self)
{
    Vec4 d;
    Vec4 b;
    Vec4 c;
    Vec4 a;
    switch (self->state) {
    case 0:
        break;
    case 4:
    case 5: {
        FUN_00022434(&c, &self->prev, &self->pos);
        d = c;
        float len = FUN_000224d8(&d, &d);
        if (len > 1e-05f) {
            float spd;
            if (self->state == 5)
                spd = FUN_00022e44(FUN_000224d8(&d, &d)) / self->runDiv;
            else
                spd = FUN_00022e44(FUN_000224d8(&d, &d)) / self->walkDiv;
            FUN_000937a0(Min(spd, DAT_002da3b8), self, -1);
        }
        FUN_00093be0(self, -1);
        break;
    }
    case 12: {
        FUN_00022434(&a, &self->prev, &self->pos);
        b = a;
        float len = FUN_000224d8(&b, &b);
        if (len < 1e-05f) {
            FUN_0012b2b0(-1.0f, self, 1, 1);
        } else {
            len = FUN_000224d8(&b, &b);
            if (len < DAT_002da3a0 * DAT_002da3a0) {
                FUN_0012b360(self, 1);
                float spd = FUN_00022e44(FUN_000224d8(&b, &b));
                spd = spd / self->walkDiv;
                FUN_000937a0(Min(spd, DAT_002da3b8), self, -1);
            } else {
                FUN_0012b3d4(self, 1);
                float spd = FUN_00022e44(FUN_000224d8(&b, &b));
                spd = spd / self->runDiv;
                FUN_000937a0(Min(spd, DAT_002da3b8), self, -1);
            }
        }
        FUN_00093be0(self, -1);
        break;
    }
    }
    self->ticks = self->ticks + 1;
}

// NEAR (lane hst-pkg-near-b): typed rewrite (Mover/Vec4, switch 0 / 4,5 / 12 with the tests in retail's order); same 176 words, 102 positional differences.
// Frame slots now match retail (a=16,c=32,b=48,d=64 via top-of-function declaration order d,b,c,a; three float temps 84/88/92).
// Open: (1) the 4/5 arm: retail stores spd to 92(sp) in BOTH division arms and reloads it after the join (`lwc1 $f1,92(sp)`, bc1fl form); ours keeps spd in $f1 across the join and spills lazily
//  in the bc1f slot. Tried: named local, block-scope vs function-scope float, pointer `float *pf`, `float *ps=&spd` (store via pointer: adds an s1 register), `float spd[1]`, the whole
//  Min(ternary-of-calls, DAT) as one expression (temp goes to slot 84). (2) case 12: retail's `len < 1e-5f` branch is bc1fl with `addiu a0,sp,48` in its slot (the else block's first word), ours plain.
// near miss from lane hst-pkg-near-b (unreviewed)
