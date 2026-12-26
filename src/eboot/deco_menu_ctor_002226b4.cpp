/* HSTMATCH module=EBOOT.BIN start=0x002226b4 end=0x00222a00 symbol=__ct__10C_002226b4Fb lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the prize display (hst/prize_display.h shows the same object as a plain record): loads the layout,
   makes the two star effects and looks up the panes and items. */
enum { STARS = 16, PANES = 2, ITEMS = 11 };

struct Texture;

struct Pane {
    int color;                /* 0x00 */
    short x;                  /* 0x04 */
    short y;                  /* 0x06 */
    short right;              /* 0x08 */
    short bottom;             /* 0x0a */
    char pad0c[0x20 - 0x0c];
    void *element;            /* 0x20 */
    int value;                /* 0x24 */
};

struct Binding {
    int pane;
    const char *name;
    int value;
};

struct Star {
    unsigned char shown;
    char pad01[0x30 - 1];
};

extern "C" {
extern float DAT_002eff88;          /* 4020: depth of the display */
Texture *FUN_00050fc0(void *);
void FUN_000511c4(Texture *, const char *path, int);
void FUN_00051398(Texture *, float depth);
}

class Stars {
public:
    Stars(const char *path);
    Texture *texture;
    char pad04[0x20 - 4];
    Star stars[STARS];
};

class B_00102e38 {
public:
    B_00102e38();
    virtual ~B_00102e38();
    char pad04[0x54 - 4];
};

class C_002226b4 : public B_00102e38 {
public:
    C_002226b4(bool choice);
    virtual ~C_002226b4();
    int unk54;                /* 0x54 */
    char pad58[0x60 - 0x58];
    int state;                /* 0x60 */
    int unk64;                /* 0x64 */
    void *panes[PANES];       /* 0x68 */
    Pane *items[ITEMS];       /* 0x70 */
    void *infoWidget;         /* 0x9c */
    void *board;              /* 0xa0 */
    void *choice;             /* 0xa4 */
    int selected;             /* 0xa8 */
    int scroll;               /* 0xac */
    bool active;              /* 0xb0 */
    bool hasChoice;           /* 0xb1 */
    bool altLayout;           /* 0xb2 */
    int unkb4;                /* 0xb4 */
    int unkb8;                /* 0xb8 */
    float left;               /* 0xbc */
    float right;              /* 0xc0 */
    float top;                /* 0xc4 */
    float bottom;             /* 0xc8 */
};

extern "C" {
extern C_002226b4 *DAT_0034a264;
extern Stars *DAT_0034a268;
extern Stars *DAT_0034a26c;
extern const char DAT_002f0dd0[];   /* "data/menu/decoration/kira1" */
extern const char DAT_002f0dfc[];   /* "data/menu/decoration/kira2" */
extern const char *DAT_002f0e34[];
extern Binding DAT_002f0ec0[];
extern const char DAT_002f0f4c[];   /* "data/menu/decoration/decorationlayouter.lay" */
extern const char DAT_002f0f78[];   /* "data/menu/decoration/decorationlayouter_nostack.lay" */
void FUN_00104118(B_00102e38 *, const char *, int);
void FUN_00103540(B_00102e38 *, float);
void *FUN_001039d8(B_00102e38 *, const char *, int);
Pane *FUN_001026b8(void *, const char *);
void FUN_000ffb3c(Pane *, int);
void FUN_0022305c(C_002226b4 *);
void *FUN_00000bcc(unsigned);
}

void *operator new(unsigned size);

static inline Texture *NewTexture()
{
    void *p = operator new(0x48);
    if (p)
        p = FUN_00050fc0(p);
    return (Texture *)p;
}

inline Stars::Stars(const char *path) : texture(0)
{
    texture = NewTexture();
    FUN_000511c4(texture, path, 0);
    FUN_00051398(texture, 100.0f + DAT_002eff88);
    for (int i = 0; i < STARS; i++)
        stars[i].shown = 0;
}

C_002226b4::C_002226b4(bool choice_)
{
    infoWidget = 0;
    DAT_0034a264 = this;
    hasChoice = choice_;
    if (hasChoice)
        FUN_00104118(this, DAT_002f0f4c, 0);
    else
        FUN_00104118(this, DAT_002f0f78, 0);
    FUN_00103540(this, DAT_002eff88);
    DAT_0034a268 = new Stars(DAT_002f0dd0);
    DAT_0034a26c = new Stars(DAT_002f0dfc);
    for (int i = 0; i < PANES; i++)
        panes[i] = FUN_001039d8(this, DAT_002f0e34[i], 0);
    for (int i = 0; i < ITEMS; i++) {
        items[i] = 0;
        if (panes[DAT_002f0ec0[i].pane]) {
            Pane *pane = FUN_001026b8(panes[DAT_002f0ec0[i].pane], DAT_002f0ec0[i].name);
            items[i] = pane;
        }
        if (items[i])
            DAT_002f0ec0[i].value = items[i]->value;
    }
    board = items[6]->element;
    if (hasChoice)
        choice = items[1]->element;
    state = -1;
    unk54 = -999;
    active = false;
    altLayout = false;
    unkb4 = 0;
    unkb8 = 0;
    unk64 = -1;
    selected = 0;
    scroll = 0;
    Pane *area = items[2];
    left = area->x;
    right = area->right;
    top = area->y;
    bottom = area->bottom;
    FUN_000ffb3c(items[3], 1);
    items[3]->color = 0x00ffffff;
    FUN_0022305c(this);
}
