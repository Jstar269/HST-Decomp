/* HSTMATCH module=EBOOT.BIN start=0x00261670 end=0x00261884 symbol=FUN_00261670 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

enum { PANELS = 3 };

struct Group;

struct Element {
    int color;
    short x;                    /* 0x04 */
    short y;                    /* 0x06 */
    char pad08[0x14 - 8];
    Group *group;               /* 0x14 */
    char pad18[0x20 - 0x18];
    Element *child;             /* 0x20 */
    char pad24[0x70 - 0x24];
    Group *clip;                /* 0x70 */
};

struct Group {
    char pad00[0x30];
};

struct Panel {
    Element *title;             /* 0x00 */
    Element *titleText;         /* 0x04 */
    short x;                    /* 0x08 */
    short y;                    /* 0x0a */
    Element *text;              /* 0x0c */
    Element *help;              /* 0x10 */
    Element *helpBack;          /* 0x14 */
    int helpColor;              /* 0x18 */
    int unk1c;
    Group textGroup;            /* 0x20 */
    Group titleGroup;           /* 0x50 */
    char pad80[0xf0 - 0x80];
};

struct Panels {
    Panel panel[PANELS];
    Element *title;             /* 0x2d0 */
    Element *back;              /* 0x2d4 */
    int selected;               /* 0x2d8 */
};

struct Names {
    const char *name[PANELS];
};

struct Layout;

extern "C" {
extern Names DAT_002fdcf4;
extern Names DAT_002fdd24;
extern Names DAT_002fdd30;
extern Names DAT_002fdd60;
extern const char DAT_002fdc40[];   /* "title0" */
extern const char DAT_002fdd6c[];   /* "titlebg0" */
Element *FUN_001026b8(Layout *, const char *name);
}

/* Finds the parts of the three panels and of the title and joins them to the panels' groups. */
extern "C" void FUN_00261670(Panels *self, Layout *layout, Layout *titleLayout)
{
    Names titles = DAT_002fdcf4;
    Names texts = DAT_002fdd24;
    Names helps = DAT_002fdd30;
    Names backs = DAT_002fdd60;
    for (unsigned i = 0; i < PANELS; i++) {
        self->panel[i].title = FUN_001026b8(layout, titles.name[i]);
        self->panel[i].titleText = FUN_001026b8(layout, texts.name[i])->child;
        self->panel[i].x = self->panel[i].title->x;
        self->panel[i].y = self->panel[i].title->y;
        self->panel[i].text = FUN_001026b8(layout, texts.name[i]);
        self->panel[i].help = FUN_001026b8(layout, helps.name[i]);
        self->panel[i].helpBack = FUN_001026b8(layout, backs.name[i]);
        self->panel[i].helpColor = self->panel[i].help->color;
        self->panel[i].title->group = &self->panel[i].titleGroup;
        self->panel[i].titleText->clip = &self->panel[i].textGroup;
        self->panel[i].help->child->clip = &self->panel[i].textGroup;
        self->panel[i].helpBack->child->clip = &self->panel[i].textGroup;
    }
    self->title = FUN_001026b8(titleLayout, DAT_002fdc40);
    self->title->group = &self->panel[0].titleGroup;
    self->back = FUN_001026b8(titleLayout, DAT_002fdd6c);
    self->back->group = &self->panel[0].titleGroup;
    self->selected = 0;
}
