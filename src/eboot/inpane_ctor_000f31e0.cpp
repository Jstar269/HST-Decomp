/* HSTMATCH module=EBOOT.BIN start=0x000f31e0 end=0x000f355c symbol=FUN_000f31e0 lang=c++ */
/* Reconstruction by an AI agent (lane p3, Claude Sonnet 5.6) from the disassembly: the form of src/sharing_main/ingame_pane_ctor_000f88a8.cpp for this module; exact match verified; names and types await human review. */

/* The object behind a part of the layout; slot 5 of its virtual interface takes a priority. */
struct PartWidget {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void SetPriority(int priority);
};

/* A part of the layout with its colour and rectangle. */
struct PanePart {
    unsigned int color;                      /* 0x00 */
    short left, top, right, bottom;          /* 0x04 */
    char pad0c[0x20 - 0x0c];
    PartWidget *widget;                      /* 0x20 */
    int handle;                              /* 0x24 */

    short CentreX() const { return (left + right) / 2; }
    short CentreY() const { return (top + bottom) / 2; }
};

/* Which layer a part comes from, its name in the layer and where its handle is stored. */
struct PaneDesc {
    int layer;
    const char *name;
    int handle;
};

struct Layer;
struct ScoreBoard;

/* The match being played. */
struct Match {
    char pad00[0x45];
    unsigned char singles;                   /* 0x45 */
};

enum { LAYERS = 4, PARTS = 80, WIDGETS = 4, FIRST_PLAYER_PART = 22 };

/* The pane shown over a match. */
struct InPane {
    void *vtable;                            /* 0x00 */
    char pad04[0x54];
    Layer *layer[LAYERS];                    /* 0x58 */
    PanePart *part[PARTS];                   /* 0x68 */
    PartWidget *widget[WIDGETS];             /* 0x1a8 */
    ScoreBoard *scoreBoard;                  /* 0x1b8 */
    char pad1bc[4];
    int unk1c0;                              /* 0x1c0 */
    char pad1c4[0x1fc - 0x1c4];
    short centreX[2];                        /* 0x1fc */
    short centreY[2];                        /* 0x200 */
    char pad204[0x21c - 0x204];
    int unk21c;                              /* 0x21c */

    /* The compiled code shows an index of another type than the loop counters. */
    void SetLayer(long index, Layer *value) { layer[index] = value; }
    void SetPart(long index, PanePart *value) { part[index] = value; }
    PanePart *Part(long index) { return part[index]; }
    void SetWidget(long index, PartWidget *value) { widget[index] = value; }
};

extern "C" {
extern char DAT_003077f4[];                  /* this pane's virtual table */
extern Match *DAT_00338b44;
extern char DAT_002d80c4[];                  /* "data/menu/inpane/inp_ingame/inpane00_doubles.lay" */
extern char DAT_002d80f8[];                  /* the layout of a singles match */
extern float DAT_002d6c9c;                   /* depth of the pane */
extern const char *DAT_002d7b14[LAYERS];     /* layer names, doubles */
extern const char *DAT_002d7ac8[LAYERS];     /* layer names, singles */
extern PaneDesc DAT_002d7cf4[PARTS];
extern int DAT_002d80b4[WIDGETS];            /* the parts whose widgets are kept */
void FUN_00102e38(InPane *pane);             /* base constructor */
void FUN_00104118(InPane *pane, const char *path, int flags);    /* loads the layout */
void FUN_00103540(InPane *pane, float depth);
void FUN_001037c8(InPane *pane, int priority);
void *FUN_00000bcc(unsigned int size);       /* operator new */
ScoreBoard *FUN_000f051c(void *memory);
Layer *FUN_001039d8(InPane *pane, const char *name, int flags);  /* finds a layer */
PanePart *FUN_001026b8(Layer *layer, const char *name);          /* finds a part */
void FUN_000ffc3c(PanePart *part, int priority);
void FUN_000f3640(InPane *pane);
void FUN_000f4cac(InPane *pane);
void FUN_000f4cf0(InPane *pane);
}

static inline bool Doubles()
{
    return (DAT_00338b44->singles != 0) ^ 1;
}

/* Allocates and constructs the score board. */
static inline ScoreBoard *NewScoreBoard()
{
    void *memory = FUN_00000bcc(0x84);

    if (memory != 0) {
        return FUN_000f051c(memory);
    }
    return (ScoreBoard *)memory;
}

/* Constructor: loads the layout of a singles or doubles match, its layers and parts. */
extern "C" InPane *FUN_000f31e0(InPane *self, int arg)
{
    FUN_00102e38(self);
    self->vtable = DAT_003077f4;
    self->scoreBoard = 0;
    self->unk21c = 0;
    if (Doubles()) {
        FUN_00104118(self, DAT_002d80c4, 0);
    } else {
        FUN_00104118(self, DAT_002d80f8, 0);
    }
    FUN_00103540(self, DAT_002d6c9c);
    FUN_001037c8(self, -251);
    self->scoreBoard = NewScoreBoard();
    for (int i = 0; i < LAYERS; i++) {
        if (Doubles()) {
            self->SetLayer(i, FUN_001039d8(self, DAT_002d7b14[i], 0));
        } else {
            self->SetLayer(i, FUN_001039d8(self, DAT_002d7ac8[i], 0));
        }
    }
    for (int i = 0; i < PARTS; i++) {
        PaneDesc *desc = &DAT_002d7cf4[i];
        PanePart *found = FUN_001026b8(self->layer[desc->layer], desc->name);

        self->SetPart(i, found);
        if (found != 0) {
            desc->handle = found->handle;
        } else {
            desc->handle = 0;
        }
    }
    for (int i = 0; i < WIDGETS; i++) {
        int index = DAT_002d80b4[i];

        if (self->part[index] != 0) {
            PartWidget *widget = self->part[index]->widget;

            self->SetWidget(i, widget);
            widget->SetPriority(-16);
        }
    }
    for (int i = 0; i < (DAT_00338b44->singles == 0 ? 4 : 2); i++) {
        FUN_000ffc3c(self->Part(FIRST_PLAYER_PART + i), -250);
    }
    self->unk1c0 = arg;
    FUN_000f3640(self);
    self->centreX[0] = self->part[62]->CentreX();
    self->centreY[0] = self->part[62]->CentreY();
    self->centreX[1] = self->part[63]->CentreX();
    self->centreY[1] = self->part[63]->CentreY();
    self->part[66]->color = 0xffffff;
    self->part[67]->color = 0xffffff;
    self->part[72]->color = 0xffffff;
    self->part[73]->color = 0xffffff;
    self->part[46]->color = 0x802a237f;
    self->part[47]->color = 0x80004b7f;
    self->part[48]->color = 0x802a237f;
    self->part[49]->color = 0x80004b7f;
    self->part[50]->color = 0x802a237f;
    self->part[51]->color = 0x80004b7f;
    self->part[52]->color = 0x802a237f;
    self->part[53]->color = 0x80004b7f;
    FUN_000f4cac(self);
    FUN_000f4cf0(self);
    return self;
}
