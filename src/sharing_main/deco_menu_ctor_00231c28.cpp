/* HSTMATCH module=hstp_trans_main.prx start=0x00231c28 end=0x00231f74 symbol=__ct__10C_00231c28Fb lang=c++ */
/* Reconstruction by an AI agent: port of deco_menu_ctor_002226b4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern float DAT_00398354;          /* 4020: depth of the display */
Texture *FUN_000518d4(void *);
void FUN_00051ad8(Texture *, const char *path, int);
void FUN_00051d38(Texture *, float depth);
}

class Stars {
public:
    Stars(const char *path);
    Texture *texture;
    char pad04[0x20 - 4];
    Star stars[STARS];
};

class B_0010873c {
public:
    B_0010873c();
    virtual ~B_0010873c();
    char pad04[0x54 - 4];
};

class C_00231c28 : public B_0010873c {
public:
    C_00231c28(bool choice);
    virtual ~C_00231c28();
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
extern C_00231c28 *DAT_003f3594;
extern Stars *DAT_003f3598;
extern Stars *DAT_003f359c;
extern const char DAT_0039919c[];   /* "data/menu/decoration/kira1" */
extern const char DAT_003991c8[];   /* "data/menu/decoration/kira2" */
extern const char *DAT_00399200[];
extern Binding DAT_0039928c[];
extern const char DAT_00399318[];   /* "data/menu/decoration/decorationlayouter.lay" */
extern const char DAT_00399344[];   /* "data/menu/decoration/decorationlayouter_nostack.lay" */
void FUN_00109a44(B_0010873c *, const char *, int);
void FUN_00108e6c(B_0010873c *, float);
void *FUN_00109304(B_0010873c *, const char *, int);
Pane *FUN_00108124(void *, const char *);
void FUN_00105470(Pane *, int);
void FUN_002325d0(C_00231c28 *);
void *FUN_00000bcc(unsigned);
}

void *operator new(unsigned size);

static inline Texture *NewTexture()
{
    void *p = operator new(0x48);
    if (p)
        p = FUN_000518d4(p);
    return (Texture *)p;
}

inline Stars::Stars(const char *path) : texture(0)
{
    texture = NewTexture();
    FUN_00051ad8(texture, path, 0);
    FUN_00051d38(texture, 100.0f + DAT_00398354);
    for (int i = 0; i < STARS; i++)
        stars[i].shown = 0;
}

C_00231c28::C_00231c28(bool choice_)
{
    infoWidget = 0;
    DAT_003f3594 = this;
    hasChoice = choice_;
    if (hasChoice)
        FUN_00109a44(this, DAT_00399318, 0);
    else
        FUN_00109a44(this, DAT_00399344, 0);
    FUN_00108e6c(this, DAT_00398354);
    DAT_003f3598 = new Stars(DAT_0039919c);
    DAT_003f359c = new Stars(DAT_003991c8);
    for (int i = 0; i < PANES; i++)
        panes[i] = FUN_00109304(this, DAT_00399200[i], 0);
    for (int i = 0; i < ITEMS; i++) {
        items[i] = 0;
        if (panes[DAT_0039928c[i].pane]) {
            Pane *pane = FUN_00108124(panes[DAT_0039928c[i].pane], DAT_0039928c[i].name);
            items[i] = pane;
        }
        if (items[i])
            DAT_0039928c[i].value = items[i]->value;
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
    FUN_00105470(items[3], 1);
    items[3]->color = 0x00ffffff;
    FUN_002325d0(this);
}
