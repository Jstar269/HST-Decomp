/* HSTMATCH module=hstp_trans_main.prx start=0x0020a2e8 end=0x0020a440 symbol=FUN_0020a2e8 lang=c++ */
/* Clone of src/eboot/usage_pane_ctor_001fbbd0.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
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

struct Movie;

struct UsagePane {
    void *vtbl;
    char pad04[0x54 - 4];
    Pane *layer[1];       /* 0x54 */
    Element *element[8];  /* 0x58 */
    Movie *movie;         /* 0x78 */
    bool visible;         /* 0x7c */
    bool closing;         /* 0x7d */
};

extern "C" {
extern char DAT_003b283c[];
extern char DAT_00396f04[]; /* "data/menu/tutorial/usage.lay" */
extern char DAT_00396f24[]; /* "data/menu/trial/trial_tutorial/usage" */
extern float DAT_00396df4;
extern const char *DAT_00396e44[1];
extern ElementDef DAT_00396ea4[8];
void FUN_0010873c(UsagePane *);
void FUN_00109a44(UsagePane *, const char *, int);
void FUN_00108e6c(float, UsagePane *);
Pane *FUN_00109304(UsagePane *, const char *, int);
Element *FUN_00108124(Pane *, const char *);
void FUN_0020a4d0(UsagePane *, int);
void *FUN_00000bcc(int);
Movie *FUN_000518d4(void *);
void FUN_00051ad8(Movie *, const char *, int);
void FUN_00051d38(float, Movie *);
}

static inline Movie *NewMovie()
{
    void *mem = FUN_00000bcc(72);
    Movie *movie = (Movie *)mem;
    if (mem != 0) {
        movie = FUN_000518d4(mem);
    }
    return movie;
}

/* `self` seen from element i: its element[0] is that element. */
static inline UsagePane *Shift(UsagePane *self, unsigned offset)
{
    return (UsagePane *)((unsigned)self + offset);
}

/* Builds the tutorial usage pane and its picture. */
extern "C" UsagePane *FUN_0020a2e8(UsagePane *self)
{
    int i;
    FUN_0010873c(self);
    self->vtbl = DAT_003b283c;
    self->movie = 0;
    FUN_00109a44(self, DAT_00396f04, 0);
    FUN_00108e6c(DAT_00396df4, self);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_00109304(self, DAT_00396e44[i], 0);
        self->layer[i]->SetPriority(-2);
    }
    for (i = 0; i < 8; i++) {
        Element *e = FUN_00108124(self->layer[DAT_00396ea4[i].layer], DAT_00396ea4[i].name);
        Shift(self, i * 4)->element[0] = e;
        if (e != 0) {
            DAT_00396ea4[i].frame = e->frame;
        }
    }
    FUN_0020a4d0(self, 0);
    self->movie = NewMovie();
    FUN_00051ad8(self->movie, DAT_00396f24, 0);
    FUN_00051d38(100.0f + DAT_00396df4, self->movie);
    self->visible = true;
    self->closing = false;
    return self;
}
