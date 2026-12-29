/* HSTMATCH module=EBOOT.BIN start=0x001bab98 end=0x001bace8 symbol=FUN_001bab98 lang=c++ */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): use the GameState callback and typed effect object; exact match verified; names and types await human review. */
#include "hst/game_state.h"

typedef struct EffectObject {
    char pad00[0x4];
    int unk04;
} EffectObject;

typedef struct EffectRef {
    EffectObject *object;
} EffectRef;

extern "C" GameState *FUN_0019d474();
extern "C" int FUN_0016b1dc(void *p);
extern "C" void *FUN_0016b3d8(void *p, int n);
extern "C" int FUN_0016b19c(void *p);
extern "C" unsigned char FUN_001baf80(int x);
extern "C" int FUN_00204570(void *p);
extern "C" void FUN_00205df4(EffectObject *a, unsigned char b, void *c, int d, int e, int f, int g);
extern "C" void FUN_001ba78c(void *a, void *b, int c);
extern "C" void FUN_001baac0(void *a, void *b, int c);

struct Rec_1bab98 {
    unsigned short w0, w1, w2, w3;
    unsigned char b8, b9, b10;
};

struct Msg_1bab98 {
    void *p;
    int a, b, c, d;
    int e;
};

struct Obj_1bab98 {
    char pad0[4];
    EffectRef *f4;
    char pad1[8];
    unsigned char f10;
    char pad2[3];
    unsigned char f14;
};

extern "C" void FUN_001bab98(Obj_1bab98 *self, void **msg, int a3)
{
    if (*(unsigned char *)*msg != 0) {
        GameState *h = FUN_0019d474();
        void *v = h->query();
        Rec_1bab98 *r = (Rec_1bab98 *)FUN_0016b3d8(v, FUN_0016b1dc(v));
        Msg_1bab98 m = {};
        m.p = v;
        m.a = r->w0;
        m.b = r->w1;
        m.c = r->w2;
        m.d = r->w3;
        m.e = FUN_0016b19c(v);
        unsigned char f = FUN_001baf80(self->f4->object->unk04);
        EffectRef *q = self->f4;
        int res = FUN_00204570(m.p);
        FUN_00205df4(q->object, f, &m, r->b8 != 0, r->b9 != 0, r->b10 != 0, res);
        self->f10 = 1;
        self->f14 = 1;
    }
    FUN_001ba78c(self, msg, a3);
    FUN_001baac0(self, msg, a3);
}
