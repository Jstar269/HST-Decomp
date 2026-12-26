/* HSTMATCH module=hstp_trans_main.prx start=0x001a9cb4 end=0x001aa400 symbol=FUN_001a9cb4 lang=c++ */
/* Reconstruction by an AI agent: port of panel_ctor_0019cb00.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d1384[];
extern const char DAT_002d1350[];
extern const char DAT_002d1344[];
extern "C" void FUN_001a7658(const char *, ...);

struct Sprite {                 /* 0x2c bytes */
    unsigned int color;
    short x0;
    short y0;
    short x1;
    short y1;
    short z;
    unsigned short flags;
    int m10;
    int m14;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    Sprite();
};

struct Vec {
    void *data;
    int count;
    int cap;
};

struct Panel {
    void *vtable;
    char pad4[0x10 - 4];
    Sprite **sprites;
    int count;
    char pad18[0x30 - 0x18];
    float f30;
    char pad34[0x44 - 0x34];
    float f44;
    char pad48[0x60 - 0x48];
    float f60;
    float f64;
    char pad68[0xd4 - 0x68];
    int fD4;
    int fD8;
    char padDC[0x114 - 0xdc];
    unsigned char f114;
    char pad115[0x120 - 0x115];
    Vec vec;
    char pad12c[0x134 - 0x12c];
    int f134;
    int f138;
    Sprite saved[3];
    int f1c0;
    float f1c4;
    float f1c8;
    float f1cc;
};

struct VPanel {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void SetDepth(float z);
};

extern char DAT_00389388[];
extern char DAT_002d2fd8[];
extern char DAT_003b122c[];
extern char DAT_003b24b4[];

extern "C" {
void FUN_001096ac(Panel *, const char *);
void FUN_00109698(Vec *);
void FUN_00111414(Panel *);
void FUN_001066f0(Panel *, void *);
void FUN_001070cc(Panel *, const char *, int);
void FUN_00105470(Sprite *, int);
void FUN_00111944(Panel *, short, short, int, unsigned char, int);
}

static inline void MoveTo(Sprite *s, short x, short y)
{
    short dx = x - s->x0;
    s->x0 = x;
    s->x1 += dx;
    short dy = y - s->y0;
    s->y0 = y;
    s->y1 += dy;
}

static inline Sprite *SpriteAt(Panel *panel, int index)
{
    if (!(index >= 0 && index < panel->count)) { FUN_001a7658(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014); for (;;) {} }
    return panel->sprites[index];
}

extern "C" Panel *FUN_001a9cb4(Panel *self, void *arg)
{
    FUN_001096ac(self, DAT_00389388);
    self->vtable = DAT_003b122c;
    FUN_00109698(&self->vec);
    FUN_00111414(self);
    self->vtable = DAT_003b24b4;
    self->f134 = 0;
    self->f138 = 0;
    self->f1c0 = 0;
    FUN_001066f0(self, arg);
    FUN_001070cc(self, DAT_002d2fd8, 7);
    ((VPanel *)self)->SetDepth(3100.0f);
    FUN_00105470(SpriteAt(self, 0), 0);
    FUN_00105470(SpriteAt(self, 1), 0);
    FUN_00105470(SpriteAt(self, 2), 1);
    MoveTo(SpriteAt(self, 1), 0, SpriteAt(self, 0)->y1);
    MoveTo(SpriteAt(self, 2), 0, SpriteAt(self, 1)->y1);
    self->fD4 = 3;
    self->fD8 = 2;
    self->f114 = 1;
    float center = (SpriteAt(self, 0)->y0 + SpriteAt(self, 1)->y0) / 2;
    Sprite *first = SpriteAt(self, 0);
    short dy = (short)center - first->y0;
    first->y0 = (short)center;
    first->y1 += dy;
    Sprite *s = self->sprites[0];
    short w = s->x1 - s->x0;
    FUN_00111944(self, 11 - w / 4, center + 2.0f, 0, 0, 3);
    self->f30 = 0.9f;
    self->f44 = 0.9f;
    self->f60 = 178.0f;
    self->f64 = 184.0f;
    self->saved[0] = *SpriteAt(self, 0);
    self->saved[1] = *SpriteAt(self, 1);
    self->saved[2] = *SpriteAt(self, 2);
    self->f1c4 = 1.0f;
    self->f1c8 = 1.0f;
    self->f1cc = 1.0f;
    MoveTo(SpriteAt(self, 6), (short)(320.0f - self->f60), (short)(105.0f - self->f64));
    SpriteAt(self, 6)->z = -512;
    return self;
}
