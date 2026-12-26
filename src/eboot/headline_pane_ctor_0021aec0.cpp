/* HSTMATCH module=EBOOT.BIN start=0x0021aec0 end=0x0021b080 symbol=FUN_0021aec0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); MATCH-PENDING matching idiom: the element address is formed by unsigned arithmetic in an inline (Shift), which keeps this + i; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
};

struct Pane {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void SetPriority(int priority);
    char pad004[0x118 - 4];
    unsigned color;  /* 0x118 */
    char pad11c[4];
    Vec4 tint;       /* 0x120 */
    void SetTint(Vec4 value) { tint = value; }
};

struct Element {
    int unk00;
    short x;     /* 0x04 */
    short unk06;
    short y;     /* 0x08 */
    char pad0a[0x20 - 0x0a];
    Pane *pane;  /* 0x20 */
    int frame;   /* 0x24 */
};

/* Named element of a layer; the constructor stores its frame value. */
struct ElementDef {
    int layer;
    const char *name;
    int frame;
};

struct HeadlinePane {
    void *vtbl;
    char pad04[0x54 - 4];
    int unk54;
    int unk58;
    char pad5c[0x64 - 0x5c];
    Pane *layer[1];       /* 0x64 */
    Element *element[4];  /* 0x68 */
    Pane *text;           /* 0x78 */
    int left;             /* 0x7c */
    int top;              /* 0x80 */
    int right;            /* 0x84 */
    int bottom;           /* 0x88 */
    int unk8c;
};

extern "C" {
extern char DAT_003097e4[];
extern char DAT_002f0000[]; /* "data/menu/lobby/lobbyinpane/midashi.lay" */
extern float DAT_002eff88;
extern const char *DAT_002effa0[1];
extern ElementDef DAT_002effcc[4];
extern int DAT_002efffc[1];
void FUN_00102e38(HeadlinePane *);
void FUN_00104118(HeadlinePane *, const char *, int);
void FUN_00103540(float, HeadlinePane *);
Pane *FUN_001039d8(HeadlinePane *, const char *, int);
Element *FUN_001026b8(Pane *, const char *);
void FUN_00022498(Vec4 *out, const Vec4 *in, float s);
void FUN_0021b1c8(HeadlinePane *);
}

/* `self` seen from element i: its array element 0 is element i. */
static inline HeadlinePane *Shift(HeadlinePane *self, unsigned offset)
{
    return (HeadlinePane *)((unsigned)self + offset);
}

static inline void SetColor(Pane *pane, unsigned color)
{
    pane->color = color;
    Vec4 in;
    Vec4 out;
    in.x = color & 0xff;
    in.y = (color >> 8) & 0xff;
    in.z = (color >> 16) & 0xff;
    in.w = (color >> 24) & 0xff;
    FUN_00022498(&out, &in, 0.008f);
    pane->SetTint(out);
}

/* Builds the lobby headline pane. */
extern "C" HeadlinePane *FUN_0021aec0(HeadlinePane *self)
{
    FUN_00102e38(self);
    self->vtbl = DAT_003097e4;
    FUN_00104118(self, DAT_002f0000, 1);
    FUN_00103540(DAT_002eff88, self);
    for (int i = 0; i < 1; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002effa0[i], 0);
        self->layer[i]->SetPriority(-3);
    }
    for (int i = 0; i < 4; i++) {
        Element *element = FUN_001026b8(self->layer[DAT_002effcc[i].layer], DAT_002effcc[i].name);
        Shift(self, i * 4)->element[0] = element;
        DAT_002effcc[i].frame = element->frame;
    }
    for (int i = 0; i < 1; i++) {
        self->text = self->element[DAT_002efffc[i]]->pane;
        SetColor(self->text, 0x80808080);
        self->text->SetPriority(-2);
    }
    self->unk54 = -999;
    self->unk58 = -999;
    self->unk8c = 0;
    self->left = self->element[1]->x;
    self->top = self->element[1]->y;
    self->right = self->element[3]->x;
    self->bottom = self->element[3]->y;
    FUN_0021b1c8(self);
    return self;
}
