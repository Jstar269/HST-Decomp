/* HSTMATCH module=hstp_trans_main.prx start=0x0021c3c8 end=0x0021c5d4 symbol=FUN_0021c3c8 lang=c99 */
/* Reconstruction by an AI agent: port of aim_shot_gate_0020d82c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/aim_shot_gate_0020d82c.c. */
extern int FUN_0001342c(void);
extern void FUN_00022478(float *, float *, float *);

struct Actor;
struct Target {
    char pad0[0x84];
    float len;              /* 0x84 */
};

struct SysA {
    char pad0[0x61];
    unsigned char f61;      /* 0x61 */
    char pad1[0x2e];
    int f90;                /* 0x90 */
    char pad2[8];
    int f9c;                /* 0x9c */
};

struct Entry {
    char pad0[0x10];
    float v[4];             /* 0x10 */
};

struct Sel {
    char pad0[0xc];
    struct Entry *base;     /* 0x0c */
    int count;              /* 0x10 */
};

struct Ring {
    char pad0[0x18];
    float f18;              /* 0x18 */
    char pad1[0x214];
    int f230;               /* 0x230 */
    int f234;               /* 0x234 */
    char pad2[0x34];
    struct Sel sel;         /* 0x26c */
};

struct SysB {
    char pad0[0x70];
    struct Actor *actors[6]; /* 0x70 */
    struct Ring *ring;      /* 0x88 */
};

struct Actor {
    char pad0[0x144];
    int f144;               /* 0x144 */
    char pad1[0x458];
    float pos[4];           /* 0x5a0 */
};

extern int FUN_000e1f50(struct SysA *, float *, int);
extern void FUN_002164c4(void *);
extern struct Target *FUN_0022492c(struct Actor *);
extern struct Target *FUN_002248ac(struct Actor *);
extern struct SysA *DAT_003e1e84;
extern struct SysB *DAT_003e19f0;
extern float DAT_00397bb4;
extern int DAT_00397bb8;

static inline float MaxF(const float *a, const float *b)
{
    return *a > *b ? *a : *b;
}

int FUN_0021c3c8(struct Actor *p)
{
    struct Ring *r;
    struct Sel *sel;
    struct Actor *node;
    float out[4];
    float pos[4];
    float m[4];
    float fa;
    float rate;
    float d;
    int flag;
    int off;

    flag = p->f144 ^ 1;
    if (DAT_003e1e84->f9c == flag)
        return 1;
    r = DAT_003e19f0->ring;
    sel = &r->sel;
    if (flag == r->f230) {
        if (DAT_003e1e84->f90 == 1) {
            if (DAT_003e1e84->f61 != 0)
                return 1;
        }
        if (p->pos[2] * r->f18 < 0.0f) {
            fa = FUN_0022492c(p)->len;
            d = fa + FUN_002248ac(p)->len;
            rate = MaxF(&DAT_00397bb4, &d);
            if ((float)(int)(FUN_0001342c() & 0xfffff800) * 4.656613e-10f < rate * 0.01f) {
                if (r->f234 >= 0) {
                    if (sel->count > 0) {
                        node = DAT_003e19f0->actors[r->f234];
                        pos[0] = node->pos[0];
                        pos[1] = node->pos[1];
                        pos[2] = node->pos[2];
                        pos[3] = node->pos[3];
                        off = 0;
                        if (sel->count == 0)
                            off = sel->count - 1;
                        FUN_00022478(m, sel->base[off].v, pos);
                        out[0] = m[0];
                        out[1] = m[1];
                        out[2] = m[2];
                        out[3] = m[3];
                        if (FUN_000e1f50(DAT_003e1e84, out, DAT_003e1e84->f90 == 1) == 0) {
                            FUN_002164c4(&DAT_00397bb8);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
