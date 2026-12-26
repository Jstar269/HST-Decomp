/* HSTMATCH module=EBOOT.BIN start=0x0020d82c end=0x0020da38 symbol=FUN_0020d82c lang=c99 */
/* Reconstruction by an AI agent from the disassembly, restarting from wip/aim_shot_gate_0020d82c.c (lane fm8) with typed members instead of offset casts, a nested return-0 layout and an inline max helper; exact match verified; MATCH-PENDING matching idiom: the entry index is spelled `count - 1` inside `if (count == 0)` (retail computes addiu count,-1 there; `-1` compiles to li); names and types await human review. */
/* Per-update gate of the AI's out-ball decision (name from the earlier wip, provisional). Returns 1 when the global
   A's +0x9c equals this actor's side flag (+0x144 ^ 1), 0 unless the ring's side (+0x230) matches, 1 when A is in mode
   1 with its +0x61 byte set. Otherwise, when the actor's z position times the ring's +0x18 is negative, a random roll
   against rate/100 decides (rate = the larger of the constant DAT_002ef9c8 and the two target lengths added): on
   success the actor-table entry named by the ring is transformed by the ring's selected entry (FUN_00022450) and
   handed to FUN_000ddd64; when that returns 0 it calls FUN_0020b600 and returns 1. Every other path returns 0. */
extern int FUN_0001342c(void);
extern void FUN_00022450(float *, float *, float *);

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

extern int FUN_000ddd64(struct SysA *, float *, int);
extern void FUN_0020b600(void *);
extern struct Target *FUN_00215a58(struct Actor *);
extern struct Target *FUN_00215a20(struct Actor *);
extern struct SysA *DAT_00338b44;
extern struct SysB *DAT_003386b0;
extern float DAT_002ef9c8;
extern int DAT_002ef9cc;

static inline float MaxF(const float *a, const float *b)
{
    return *a > *b ? *a : *b;
}

int FUN_0020d82c(struct Actor *p)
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
    if (DAT_00338b44->f9c == flag)
        return 1;
    r = DAT_003386b0->ring;
    sel = &r->sel;
    if (flag == r->f230) {
        if (DAT_00338b44->f90 == 1) {
            if (DAT_00338b44->f61 != 0)
                return 1;
        }
        if (p->pos[2] * r->f18 < 0.0f) {
            fa = FUN_00215a58(p)->len;
            d = fa + FUN_00215a20(p)->len;
            rate = MaxF(&DAT_002ef9c8, &d);
            if ((float)(int)(FUN_0001342c() & 0xfffff800) * 4.656613e-10f < rate * 0.01f) {
                if (r->f234 >= 0) {
                    if (sel->count > 0) {
                        node = DAT_003386b0->actors[r->f234];
                        pos[0] = node->pos[0];
                        pos[1] = node->pos[1];
                        pos[2] = node->pos[2];
                        pos[3] = node->pos[3];
                        off = 0;
                        if (sel->count == 0)
                            off = sel->count - 1;
                        FUN_00022450(m, sel->base[off].v, pos);
                        out[0] = m[0];
                        out[1] = m[1];
                        out[2] = m[2];
                        out[3] = m[3];
                        if (FUN_000ddd64(DAT_00338b44, out, DAT_00338b44->f90 == 1) == 0) {
                            FUN_0020b600(&DAT_002ef9cc);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
