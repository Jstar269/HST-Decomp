/* HSTMATCH module=hstp_trans_main.prx start=0x000963ec end=0x0009663c symbol=FUN_000963ec lang=c99 */
/* Reconstruction by an AI agent: port of set_matrix_out_000944c8.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_00378b80[];
extern const char DAT_00378d60[];
extern const char DAT_00378bd0[];
extern const char DAT_00378d6c[];
extern const char DAT_00378d80[];
extern void FUN_00094494(const char *, ...);
extern int FUN_0002fea8(int, int);

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float f[16];
} Mat;

typedef struct {
    Vec4 v;
    Vec4 m;
    int idx;
    int i;
} Out;

typedef struct {
    char pad[0x8c];
    int *src;
    char pad2[0x160 - 0x90];
    Mat *base;
} Ctx;

extern void FUN_0009663c(Out *, Vec4 *, Vec4 *, Vec4 *);

static inline int Map(int a, int b)
{
    if (a != 0)
        return FUN_0002fea8(a, b);
    return -1;
}

void FUN_000963ec(Out *out, Vec4 *in, Ctx *ctx)
{
    Vec4 v;
    Mat tmp;
    int idx;
    int i;

    v = *in;
    if (!out->idx) {
        FUN_00094494(DAT_00378b80, DAT_00378d60, DAT_00378bd0, 1642);
        for (;;) {}
    }
    if (!out->i) {
        FUN_00094494(DAT_00378b80, DAT_00378d6c, DAT_00378bd0, 1643);
        for (;;) {}
    }
    if (v.w == 0.0f) {
        out->m.x = 0.0f;
        out->m.y = 0.0f;
        out->m.z = 0.0f;
        out->m.w = 0.0f;
    } else if (v.w == -1.0f) {
        if (out->m.w == 0.0f) {
            out->m.x = 0.0f;
            out->m.y = 0.0f;
            out->m.z = 0.0f;
            v.w = 0.0f;
            out->m.w = 0.0f;
        }
    } else {
        v.w = 1.0f;
        if (out->v.w == 0.0f) {
            if (ctx == 0 || ctx->src == 0) {
                *(int *)&out->m.x = 0;
                *(int *)&out->m.y = 0;
                *(int *)&out->m.z = 0;
                *(int *)&out->m.w = 0;
            } else {
                Mat *m;
                idx = Map(ctx->src[2], out->idx);
                if (!(idx >= 0)) {
                    FUN_00094494(DAT_00378b80, DAT_00378d80, DAT_00378bd0, 1680);
                    for (;;) {}
                }
                m = &ctx->base[idx];
                for (i = 0; i < 8; i++)
                    tmp.f[i] = m->f[i];
                for (i = 8; i < 16; i++)
                    tmp.f[i] = m->f[i];
                FUN_0009663c(out, &out->m, (Vec4 *)&tmp.f[8], (Vec4 *)&tmp.f[4]);
            }
        }
    }
    out->v = v;
}
