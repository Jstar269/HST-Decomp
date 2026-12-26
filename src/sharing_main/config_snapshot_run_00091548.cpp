/* HSTMATCH module=hstp_trans_main.prx start=0x00091548 end=0x000917c8 symbol=FUN_00091548 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/config_snapshot_run_0008f948.cpp, its twin: addresses substituted by try/twins-20261026/port.py, the missing symbol decoded from retail; no other change); exact match verified; names and types await human review. */
/* Sibling of FUN_000918d8 (same local config copy, written as explicit member-copy-ctor calls); here the last FUN_000c5cc0 argument is (float)n / FRAME_RATE (30.0f) and the follow-up call is FUN_000903c8(self, 2). */

#define FRAME_RATE 30.0f

struct Vec4 { float x, y, z, w; } __attribute__((aligned(16)));
struct Mat4 { float m[16]; } __attribute__((aligned(16)));
struct M144 { float m[36]; } __attribute__((aligned(16)));
struct Four { int v; };
struct Tag { };

/* Configuration block: vtable, four position vectors, three matrices and per-item data; copied into a local snapshot below. */
struct Cfg {
    void *vtbl;
    int unk04;
    int pad[2];
    Vec4 a, b, c, d;
    Mat4 e, f, g;
    float h[9];
    Four i;
    M144 j;
    unsigned char k;
    int count;   /* the snapshot loop ends once this is above zero */
};

struct Self {  /* the Cfg block comes first */
    Cfg cfg;
    char pad1[0x264 - sizeof(Cfg)];
    int unk264;
    int unk268;
    int listA[3];
    int listB[3];
    unsigned char unk284;
    char pad2[3];
    int unk288;
    char pad3[4];
    char unk290;
};

extern "C" {
extern char __vt__10C_000c24a8;
extern char *DAT_003e19f0;
extern void FUN_000c5cc0(Self *, Vec4 *, Vec4 *, float, float, float, int *, float);
extern void FUN_00055be8(void *, Vec4 *);
extern void FUN_00092d18(void *, int, Tag);
extern void *FUN_0004c898(void *, void *);
extern void *FUN_0005931c(void *, void *);
extern void *FUN_000918c8(void *, void *);
extern void *FUN_000917c8(void *, void *);
extern void FUN_0008f3b8(void *, int, char, int, Vec4);
extern void FUN_000903c8(void *, int);
extern void FUN_000c6270(float, float, Cfg *, int);
extern void *FUN_000c5c78(void *, int);
}

/* Starts the object at pos with velocity vel, then steps a snapshot of its configuration (value n frames at 30 per second)
   until the count becomes positive, recording each step on the first list. */
extern "C" void FUN_00091548(Self *self, Vec4 *pos, Vec4 *vel, int n)
{
    int tmp;
    Vec4 v2 = *pos; /* by-value copies handed to the base setup */
    Vec4 v3 = *vel;
    Cfg cfg;
    Vec4 v;
    int i;

    tmp = self->cfg.i.v;
    FUN_000c5cc0(self, &v2, &v3, 0.0f, 0.0f, 0.0f, &tmp, (float)n / FRAME_RATE);

    self->unk284 = 0;
    self->unk288 = 0;
    self->unk268 = 0;

    v = self->cfg.a;
    FUN_00055be8(&self->unk290, &v);

    FUN_00092d18(&self->listA[0], self->listA[1], Tag());
    FUN_00092d18(&self->listB[0], self->listB[1], Tag());

    cfg.vtbl = &__vt__10C_000c24a8;
    cfg.unk04 = self->cfg.unk04;
    FUN_0004c898(&cfg.a, &self->cfg.a);
    FUN_0004c898(&cfg.b, &self->cfg.b);
    FUN_0004c898(&cfg.c, &self->cfg.c);
    FUN_0004c898(&cfg.d, &self->cfg.d);
    FUN_0005931c(&cfg.e, &self->cfg.e);
    FUN_0005931c(&cfg.f, &self->cfg.f);
    FUN_0005931c(&cfg.g, &self->cfg.g);
    cfg.h[0] = self->cfg.h[0];
    cfg.h[1] = self->cfg.h[1];
    cfg.h[2] = self->cfg.h[2];
    cfg.h[3] = self->cfg.h[3];
    cfg.h[4] = self->cfg.h[4];
    cfg.h[5] = self->cfg.h[5];
    cfg.h[6] = self->cfg.h[6];
    cfg.h[7] = self->cfg.h[7];
    cfg.h[8] = self->cfg.h[8];
    FUN_000918c8(&cfg.i, &self->cfg.i);
    FUN_000917c8(&cfg.j, &self->cfg.j);
    cfg.k = self->cfg.k;
    cfg.count = self->cfg.count;

    i = 0;
    while (1) {
        Vec4 lv = cfg.a;
        FUN_0008f3b8(&self->listA[0], i, 1, cfg.unk04, lv);
        if (cfg.count > 0)
            break;
        i++;
        FUN_000c6270(1.0f, 0.0f, &cfg, 0);
    }

    FUN_000903c8(self, 2);
    if (*(int *)(DAT_003e19f0 + 0x3c) == 7)
        self->unk264 = 1;
    FUN_000c5c78(&cfg, -1);
}
