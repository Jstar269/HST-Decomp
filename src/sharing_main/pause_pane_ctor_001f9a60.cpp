/* HSTMATCH module=hstp_trans_main.prx start=0x001f9a60 end=0x001f9c3c symbol=FUN_001f9a60 lang=c++ */
/* Clone of src/eboot/pause_pane_ctor_001eb784.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); MATCH-PENDING matching idiom: the element address is formed by unsigned arithmetic in an inline (Shift), which keeps this + i; exact match verified; names and types await human review. */

struct Pane {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void SetPriority(int priority);
};

struct Element {
    char pad00[0x20];
    Pane *pane;  /* 0x20 */
    int frame;   /* 0x24 */
};

/* Named element of a layer; the constructor stores its frame value. */
struct ElementDef {
    int layer;
    const char *name;
    int frame;
};

struct PauseCursor {
    int unk00[6];
};

struct PausePane {
    void *vtbl;
    char pad04[0x54 - 4];
    Pane *layer[5];        /* 0x54 */
    Element *element[28];  /* 0x68 */
    Pane *button[2];       /* 0xd8 */
    int unke0;
    int unke4[2];          /* 0xe4 */
    PauseCursor cursor[2]; /* 0xec */
    int unk11c[2];
    int unk124[2];
    bool unk12c;
    bool unk12d;
    bool unk12e;
    bool unk12f;
    char pad130[4];
    int unk134;
    int unk138;
};

extern "C" {
extern char DAT_003b274c[];
extern char DAT_0039630c[]; /* "data/menu/inpane/inp_newpouse/inp_pouse.lay" */
extern float DAT_003940f0;
extern const char *DAT_00396070[5];
extern ElementDef DAT_003961b4[28];
extern int DAT_00396304[2];
void FUN_0010873c(PausePane *);
void FUN_00109a44(PausePane *, const char *, int);
void FUN_00108e6c(float, PausePane *);
Pane *FUN_00109304(PausePane *, const char *, int);
Element *FUN_00108124(Pane *, const char *);
void FUN_00105570(Element *, int);
}

/* `self` seen from element i: its array element 0 is element i. */
static inline PausePane *Shift(PausePane *self, unsigned offset)
{
    return (PausePane *)((unsigned)self + offset);
}

/* Element whose array offset is `offset` bytes. */
static inline Element *ElementAt(const PausePane *self, unsigned long offset)
{
    return ((const PausePane *)((unsigned long)self + offset))->element[0];
}

/* Builds the pause pane: layers, named elements and the two buttons. */
extern "C" PausePane *FUN_001f9a60(PausePane *self)
{
    FUN_0010873c(self);
    self->vtbl = DAT_003b274c;
    FUN_00109a44(self, DAT_0039630c, 0);
    FUN_00108e6c(DAT_003940f0, self);
    for (int i = 0; i < 5; i++) {
        (Shift(self, i * 4)->layer[0] = FUN_00109304(self, DAT_00396070[i], 0))->SetPriority(-2);
    }
    for (int i = 0; i < 28; i++) {
        Element *element = FUN_00108124(self->layer[DAT_003961b4[i].layer], DAT_003961b4[i].name);
        Shift(self, i * 4)->element[0] = element;
        if (element != 0) {
            FUN_00105570(element, -256);
            DAT_003961b4[i].frame = ElementAt(self, i * 4)->frame;
        }
    }
    int i = 0;
    const int *source = DAT_00396304;
    for (; i < 2; source++, i++) {
        Pane *&button = Shift(self, i * 4)->button[0];
        button = self->element[*source]->pane;
        button->SetPriority(-16);
    }
    self->unke0 = 1;
    for (int i = 0; i < 2; i++) {
        self->unke4[i] = 0;
        self->unk11c[i] = 0;
        self->unk124[i] = -1;
        self->cursor[i].unk00[0] = 0;
        self->cursor[i].unk00[1] = 0;
        self->cursor[i].unk00[2] = 0;
        self->cursor[i].unk00[3] = 0;
        self->cursor[i].unk00[4] = 0;
        self->cursor[i].unk00[5] = 0;
    }
    self->unk12c = false;
    self->unk12d = false;
    self->unk12e = false;
    self->unk12f = false;
    self->unk134 = 0;
    self->unk138 = 0;
    return self;
}
