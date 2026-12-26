/* HSTMATCH module=EBOOT.BIN start=0x001fbbd0 end=0x001fbd28 symbol=FUN_001fbbd0 lang=c++ */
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
extern char DAT_00309570[];
extern char DAT_002eeec8[]; /* "data/menu/tutorial/usage.lay" */
extern char DAT_002eeee8[]; /* "data/menu/trial/trial_tutorial/usage" */
extern float DAT_002eedb8;
extern const char *DAT_002eee08[1];
extern ElementDef DAT_002eee68[8];
void FUN_00102e38(UsagePane *);
void FUN_00104118(UsagePane *, const char *, int);
void FUN_00103540(float, UsagePane *);
Pane *FUN_001039d8(UsagePane *, const char *, int);
Element *FUN_001026b8(Pane *, const char *);
void FUN_001fbdb8(UsagePane *, int);
void *FUN_00000bcc(int);
Movie *FUN_00050fc0(void *);
void FUN_000511c4(Movie *, const char *, int);
void FUN_00051398(float, Movie *);
}

static inline Movie *NewMovie()
{
    void *mem = FUN_00000bcc(72);
    Movie *movie = (Movie *)mem;
    if (mem != 0) {
        movie = FUN_00050fc0(mem);
    }
    return movie;
}

/* `self` seen from element i: its element[0] is that element. */
static inline UsagePane *Shift(UsagePane *self, unsigned offset)
{
    return (UsagePane *)((unsigned)self + offset);
}

/* Builds the tutorial usage pane and its picture. */
extern "C" UsagePane *FUN_001fbbd0(UsagePane *self)
{
    int i;
    FUN_00102e38(self);
    self->vtbl = DAT_00309570;
    self->movie = 0;
    FUN_00104118(self, DAT_002eeec8, 0);
    FUN_00103540(DAT_002eedb8, self);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002eee08[i], 0);
        self->layer[i]->SetPriority(-2);
    }
    for (i = 0; i < 8; i++) {
        Element *e = FUN_001026b8(self->layer[DAT_002eee68[i].layer], DAT_002eee68[i].name);
        Shift(self, i * 4)->element[0] = e;
        if (e != 0) {
            DAT_002eee68[i].frame = e->frame;
        }
    }
    FUN_001fbdb8(self, 0);
    self->movie = NewMovie();
    FUN_000511c4(self->movie, DAT_002eeee8, 0);
    FUN_00051398(100.0f + DAT_002eedb8, self->movie);
    self->visible = true;
    self->closing = false;
    return self;
}
