/* HSTMATCH module=hstp_trans_main.prx start=0x002b5194 end=0x002b53a8 symbol=FUN_002b5194 lang=c++ */
/* Clone of src/eboot/history_pane_ctor_002a5a04.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); MATCH-PENDING matching idiom: the element address is formed by unsigned arithmetic in an inline (Shift), which keeps this + i; exact match verified; names and types await human review. */

struct Pane {
    virtual void f0();
    virtual void Show(int on);
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void SetPriority(int priority);
    char pad004[0xd8 - 4];
    int unkd8;
    char pad0dc[0x114 - 0xdc];
    bool unk114;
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

struct Movie;

struct HistoryRow {
    int unk00[4];
    int unk10[4];
};

struct HistoryPane {
    void *vtbl;
    char pad004[0x54 - 4];
    Pane *layer[4];        /* 0x54 */
    Element *element[55];  /* 0x64 */
    Pane *button[14];      /* 0x140 */
    Pane *cursor;          /* 0x178 */
    bool unk17c;
    char pad17d[0x880 - 0x17d];
    int unk880;
    int unk884;
    int unk888;
    int unk88c;
    int unk890;
    int unk894;
    HistoryRow row[102];   /* 0x898 */
    bool unk1558;
    char pad1559[0x1700 - 0x1559];
    Movie *movie;          /* 0x1700 */
};

extern "C" {
extern char DAT_003b3224[];
extern char DAT_003aa0ac[]; /* "data/menu/ad_history/ad_history_01.lay" */
extern const char *DAT_003a9bf0[4];
extern ElementDef DAT_003a9de0[55];
extern int DAT_003aa074[14];
void FUN_0010873c(HistoryPane *);
void FUN_00109a44(HistoryPane *, const char *, int);
void FUN_00108e6c(float, HistoryPane *);
Pane *FUN_00109304(HistoryPane *, const char *, int);
Element *FUN_00108124(Pane *, const char *);
void *FUN_00000bcc(int);
Movie *FUN_000518d4(void *);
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

static inline void ClearRows(HistoryRow *first, HistoryRow *last)
{
    do {
        for (int i = 0; i < 4; i++) {
            first->unk00[i] = 0;
            first->unk10[i] = 0;
        }
        first++;
    } while (first < last);
}

/* `self` seen from element i: its array element 0 is element i. */
static inline HistoryPane *Shift(HistoryPane *self, unsigned offset)
{
    return (HistoryPane *)((unsigned)self + offset);
}

/* Builds the first ad-hoc history page: layers, named elements, buttons and cursor. */
extern "C" HistoryPane *FUN_002b5194(HistoryPane *self)
{
    FUN_0010873c(self);
    self->vtbl = DAT_003b3224;
    ClearRows(self->row, self->row + 102);
    FUN_00109a44(self, DAT_003aa0ac, 0);
    FUN_00108e6c(1000.0f, self);
    self->movie = NewMovie();
    for (int i = 0; i < 4; i++) {
        (Shift(self, i * 4)->layer[0] = FUN_00109304(self, DAT_003a9bf0[i], 0))->SetPriority(-2048);
    }
    for (int i = 0; i < 55; i++) {
        Element *element = FUN_00108124(self->layer[DAT_003a9de0[i].layer], DAT_003a9de0[i].name);
        Shift(self, i * 4)->element[0] = element;
        DAT_003a9de0[i].frame = element->frame;
    }
    int i = 0;
    const int *source = DAT_003aa074;
    for (; i < 14; source++, i++) {
        Pane *&button = Shift(self, i * 4)->button[0];
        button = self->element[*source]->pane;
        button->SetPriority(-1808);
    }
    self->unk17c = false;
    self->cursor = self->element[0]->pane;
    self->cursor->SetPriority(-16);
    Pane *cursor = self->cursor;
    cursor->unkd8 = 0;
    cursor->unk114 = true;
    self->cursor->Show(1);
    self->unk880 = 0;
    self->unk1558 = false;
    self->unk884 = 9;
    self->unk888 = 0;
    self->unk88c = 0;
    self->unk890 = 0;
    self->unk894 = 0;
    return self;
}
