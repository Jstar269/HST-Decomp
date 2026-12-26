/* HSTMATCH module=hstp_trans_main.prx start=0x000f88a8 end=0x000f8c24 symbol=FUN_000f88a8 lang=c++ */
/* Reconstruction by an AI agent (lane p3, Claude Sonnet 5.6) from the disassembly, after an exact draft cloned from src/eboot/inpane_ctor_000f31e0.cpp, rewritten with typed lists; exact match verified; names and types await human review. */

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
extern char DAT_003b0ac0[];                  /* this pane's virtual table */
extern Match *DAT_003e1e84;
extern char DAT_0037ee9c[];                  /* "data/menu/inpane/inp_ingame/inpane00_doubles.lay" */
extern char DAT_0037eed0[];                  /* the layout of a singles match */
extern float DAT_0037da74;                   /* depth of the pane */
extern const char *DAT_0037e8ec[LAYERS];     /* layer names, doubles */
extern const char *DAT_0037e8a0[LAYERS];     /* layer names, singles */
extern PaneDesc DAT_0037eacc[PARTS];
extern int DAT_0037ee8c[WIDGETS];            /* the parts whose widgets are kept */
void FUN_0010873c(InPane *pane);             /* base constructor */
void FUN_00109a44(InPane *pane, const char *path, int flags);    /* loads the layout */
void FUN_00108e6c(InPane *pane, float depth);
void FUN_001090f4(InPane *pane, int priority);
void *FUN_00000bcc(unsigned int size);       /* operator new */
ScoreBoard *FUN_000f5be4(void *memory);
Layer *FUN_00109304(InPane *pane, const char *name, int flags);  /* finds a layer */
PanePart *FUN_00108124(Layer *layer, const char *name);          /* finds a part */
void FUN_00105570(PanePart *part, int priority);
void FUN_000f8d08(InPane *pane);
void FUN_000fa3a0(InPane *pane);
void FUN_000fa3e4(InPane *pane);
}

static inline bool Doubles()
{
    return (DAT_003e1e84->singles != 0) ^ 1;
}

/* Allocates and constructs the score board. */
static inline ScoreBoard *NewScoreBoard()
{
    void *memory = FUN_00000bcc(0x84);

    if (memory != 0) {
        return FUN_000f5be4(memory);
    }
    return (ScoreBoard *)memory;
}

/* Constructor: loads the layout of a singles or doubles match, its layers and parts. */
extern "C" InPane *FUN_000f88a8(InPane *self, int arg)
{
    FUN_0010873c(self);
    self->vtable = DAT_003b0ac0;
    self->scoreBoard = 0;
    self->unk21c = 0;
    if (Doubles()) {
        FUN_00109a44(self, DAT_0037ee9c, 0);
    } else {
        FUN_00109a44(self, DAT_0037eed0, 0);
    }
    FUN_00108e6c(self, DAT_0037da74);
    FUN_001090f4(self, -251);
    self->scoreBoard = NewScoreBoard();
    for (int i = 0; i < LAYERS; i++) {
        if (Doubles()) {
            self->SetLayer(i, FUN_00109304(self, DAT_0037e8ec[i], 0));
        } else {
            self->SetLayer(i, FUN_00109304(self, DAT_0037e8a0[i], 0));
        }
    }
    for (int i = 0; i < PARTS; i++) {
        PaneDesc *desc = &DAT_0037eacc[i];
        PanePart *found = FUN_00108124(self->layer[desc->layer], desc->name);

        self->SetPart(i, found);
        if (found != 0) {
            desc->handle = found->handle;
        } else {
            desc->handle = 0;
        }
    }
    for (int i = 0; i < WIDGETS; i++) {
        int index = DAT_0037ee8c[i];

        if (self->part[index] != 0) {
            PartWidget *widget = self->part[index]->widget;

            self->SetWidget(i, widget);
            widget->SetPriority(-16);
        }
    }
    for (int i = 0; i < (DAT_003e1e84->singles == 0 ? 4 : 2); i++) {
        FUN_00105570(self->Part(FIRST_PLAYER_PART + i), -250);
    }
    self->unk1c0 = arg;
    FUN_000f8d08(self);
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
    FUN_000fa3a0(self);
    FUN_000fa3e4(self);
    return self;
}
