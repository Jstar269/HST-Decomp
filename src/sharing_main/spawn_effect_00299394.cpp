/* HSTMATCH module=hstp_trans_main.prx start=0x00299394 end=0x00299518 symbol=FUN_00299394 lang=c++ */
/* Clone of src/eboot/spawn_effect_00287c60.cpp (hstclone.py tag c21sn2s) corrected by an AI agent (Codex, gpt-6.3-astra): type the effect anchor returned by each source; exact match verified; names and types await human review. */
typedef struct Anchor {
    char pad00[0x60];
    float x;
    float y;
    float z;
    float w;
} Anchor;

typedef struct AnchorSource {
    char pad00[0x58];
    Anchor *unk58;
    char pad5c[0x14];
    Anchor *unk70;
} AnchorSource;

struct Vec4 { float x, y, z, w; } __attribute__((aligned(16)));
struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Fx {
  void *vptr;
  int unk4;
  char pad8[8];
  Mat4 m;
  int unk50;
  float unk54;
  float unk58;
  int unk5c;
  unsigned char unk60;
  char pad61[0x70 - 0x61];
};

struct Game { char pad[0x164]; void *effects; /* 0x164 list the effect is submitted to */ };

struct Node {
    Node *next;
    Node *prev;
};

/* 24-byte request record queued when the delay is positive. */
struct Req {
    int type;
    int delay;
    int mode;
    int a;
    int b;
    float f;
};

struct Obj {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual int m11();
    char pad[0x60];
    int count;
    Node sentinel;
};

enum { REQ_TYPE_4F = 0x4f }; /* request kind, named by its hex value */

extern "C" {
extern char DAT_003b0808;
extern char DAT_003b0830;
extern Mat4 DAT_002cc260;
extern Game *DAT_003f344c;
Fx *FUN_000d24e4(Fx *);
void FUN_0005931c(Mat4 *, Mat4 *);
void FUN_00068be4(void *, Fx *);
void FUN_0029ace0(void *out, void *vec, void *list, void *key);
AnchorSource *FUN_0029a220(void *);
AnchorSource *FUN_0029a28c(void *);
}

/* With delay below 1 spawn the effect at the owner object's position; otherwise queue a request. */
extern "C" void FUN_00299394(Obj *self, int a1, int a2, int delay, float dt)
{
    if (delay < 1) {
        Fx fx;
        FUN_000d24e4(&fx);
        fx.vptr = &DAT_003b0830;
        FUN_0005931c(&fx.m, &DAT_002cc260);
        fx.unk54 = 1.0f;
        fx.unk50 = 0;
        fx.unk5c = 0;
        fx.unk60 = 0;
        fx.unk58 = 3000.0f;
        Anchor *anchor = 0;
        switch (self->m11()) {
        case 2:
        case 3:
            anchor = FUN_0029a220(self)->unk58;
            break;
        case 4:
            anchor = FUN_0029a28c(self)->unk70;
            break;
        }
        if (anchor != 0) {
            fx.unk50 = a1;
            fx.m.r3.x = anchor->x;
            fx.m.r3.y = anchor->y;
            fx.m.r3.z = anchor->z;
            fx.m.r3.w = anchor->w;
            fx.unk54 = dt;
            fx.unk58 = 3500.0f;
            FUN_00068be4(DAT_003f344c->effects, &fx);
        }
        fx.vptr = &DAT_003b0808;
    } else {
        Req req;
        Node *out;
        req.type = REQ_TYPE_4F;
        req.mode = 3;
        Node *sentinel = &self->sentinel;
        req.delay = delay;
        req.a = a1;
        req.b = a2;
        req.f = dt;
        FUN_0029ace0(&out, &self->count, &sentinel, &req);
    }
}
