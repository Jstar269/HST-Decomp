/* HSTMATCH module=hstp_trans_main.prx start=0x0022a434 end=0x0022a5f4 symbol=FUN_0022a434 lang=c++ */
/* Clone of src/eboot/headline_pane_ctor_0021aec0.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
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
extern char DAT_003b2ab0[];
extern char DAT_003983cc[]; /* "data/menu/lobby/lobbyinpane/midashi.lay" */
extern float DAT_00398354;
extern const char *DAT_0039836c[1];
extern ElementDef DAT_00398398[4];
extern int DAT_003983c8[1];
void FUN_0010873c(HeadlinePane *);
void FUN_00109a44(HeadlinePane *, const char *, int);
void FUN_00108e6c(float, HeadlinePane *);
Pane *FUN_00109304(HeadlinePane *, const char *, int);
Element *FUN_00108124(Pane *, const char *);
void FUN_000224c0(Vec4 *out, const Vec4 *in, float s);
void FUN_0022a73c(HeadlinePane *);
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
    FUN_000224c0(&out, &in, 0.008f);
    pane->SetTint(out);
}

/* Builds the lobby headline pane. */
extern "C" HeadlinePane *FUN_0022a434(HeadlinePane *self)
{
    FUN_0010873c(self);
    self->vtbl = DAT_003b2ab0;
    FUN_00109a44(self, DAT_003983cc, 1);
    FUN_00108e6c(DAT_00398354, self);
    for (int i = 0; i < 1; i++) {
        self->layer[i] = FUN_00109304(self, DAT_0039836c[i], 0);
        self->layer[i]->SetPriority(-3);
    }
    for (int i = 0; i < 4; i++) {
        Element *element = FUN_00108124(self->layer[DAT_00398398[i].layer], DAT_00398398[i].name);
        Shift(self, i * 4)->element[0] = element;
        DAT_00398398[i].frame = element->frame;
    }
    for (int i = 0; i < 1; i++) {
        self->text = self->element[DAT_003983c8[i]]->pane;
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
    FUN_0022a73c(self);
    return self;
}
