/* HSTMATCH module=hstp_trans_main.prx start=0x002b7e50 end=0x002b85a0 symbol=__ct__11HistoryPageFv lang=c++ */
/* Reconstruction by an AI agent: port of history_page_ctor_002a8694.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

enum {
    HISTORY_ROWS = 5,
    HISTORY_CELLS = 26,
    HISTORY_PLAYERS = 4,
    HISTORY_LAYERS = 6,
    HISTORY_SPRITES = 136,
    HISTORY_NOTES = 1,
    ROW_HEIGHT = 32
};

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));
struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

/* Layer or text of the layout. */
struct Widget {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void SetColor(unsigned);
    virtual void SetPriority(int);
    char pad04[0x60 - 4];
    float x;             /* 0x60 */
    float y;             /* 0x64 */
    char pad68[0xd8 - 0x68];
    int unkd8;           /* 0xd8 */
    int unkdc;           /* 0xdc */
    int unke0;           /* 0xe0 */
    char pade4[0x114 - 0xe4];
    u8 unk114;           /* 0x114 */
    void Rewind() { unkd8 = 0; unk114 = 1; }
    void SetPages(int a, int b) { unkd8 = a; unkdc = b; }
};

struct Sprite {
    char pad00[0x20];
    Widget *text;        /* 0x20 */
    int tile;            /* 0x24 */
};

struct Camera;
extern "C" Camera *FUN_0005c2f8(Camera *);
extern "C" void *FUN_00000bcc(unsigned);
extern "C" float FUN_0000c018(float);

extern "C" void FUN_0005d42c(Camera *, int, const Vec4 *);
extern "C" void FUN_0005d4fc(Camera *, int, const Vec4 *);
struct Camera {
    char pad000[0x1d0];
    Vec4 eye;            /* 0x1d0 */
    Vec4 target;         /* 0x1e0 */
    Vec4 up;             /* 0x1f0 */
    float fov;           /* 0x200 */
    float aspect;        /* 0x204 */
    float zNear;         /* 0x208 */
    int zMin;            /* 0x20c */
    int zMax;            /* 0x210 */
    float tanHalfFov;    /* 0x214 */
    char pad218[0x2c0 - 0x218];
    void SetEye(const Vec4 &v) { eye = v; }
    void SetTarget(const Vec4 &v) { target = v; }
    void SetUp(const Vec4 &v) { up = v; }
    void SetFar(int v) { zMax = v; }
    void SetNear(int v) { zMin = v; }
    void SetAspect(float v) { aspect = v; }
    void SetPlane(float v) { zNear = v; }
    void SetLight(int i, const Vec4 &v) { FUN_0005d42c(this, i, &v); }
    void SetColor(int i, const Vec4 &v) { FUN_0005d4fc(this, i, &v); }
    void SetFov(float f)
    {
        fov = f;
        tanHalfFov = FUN_0000c018(0.008726646f * fov);
    }
};

static inline Camera *NewCamera()
{
    Camera *c = (Camera *)FUN_00000bcc(sizeof(Camera));
    if (c)
        c = FUN_0005c2f8(c);
    return c;
}

struct Alloc {};
struct IndexList {
    int *data;
    unsigned size;
    unsigned cap;
    IndexList();
    ~IndexList();
    void shrink(int n, Alloc) { size -= n; }
};

struct SpriteDef { int group; const char *name; int tile; };
struct TextCell { char unk0; char text[63]; };

/* Base of the menu pages. */
struct B_0010873c {
    B_0010873c();
    virtual void v0();
    char pad04[0x54 - 4];
};

/* Page 3 of the VS history. */
struct HistoryPage : B_0010873c {
    int unk54[3];                       /* 0x0054 */
    Widget *layer[HISTORY_LAYERS];      /* 0x0060 */
    Sprite *sprite[HISTORY_SPRITES];    /* 0x0078 */
    Widget *rowLayer[HISTORY_ROWS][HISTORY_LAYERS]; /* 0x0298 */
    Sprite *match[HISTORY_ROWS][HISTORY_SPRITES];   /* 0x0310 */
    Widget *head[HISTORY_CELLS];        /* 0x0db0 */
    Widget *cell[HISTORY_ROWS][HISTORY_CELLS];      /* 0x0e18 */
    Widget *note[HISTORY_ROWS][HISTORY_NOTES];      /* 0x1020 */
    Widget *title;                      /* 0x1034 */
    Widget *pages;                      /* 0x1038 */
    TextCell text[HISTORY_ROWS][HISTORY_CELLS];     /* 0x103c */
    char pad30bc[4];
    int unk30c0;                        /* 0x30c0 */
    u8 side;                            /* 0x30c4 */
    u8 open;                            /* 0x30c5 */
    u8 unk30c6;                         /* 0x30c6 */
    int cursor;                         /* 0x30c8 */
    int top;                            /* 0x30cc */
    int rows;                           /* 0x30d0 */
    int unk30d4[4];                     /* 0x30d4 */
    int unk30e4;                        /* 0x30e4 */
    int unk30e8;                        /* 0x30e8 */
    IndexList list[2];                  /* 0x30ec */
    int item[HISTORY_PLAYERS];          /* 0x3104 */
    u8 unk3114;                         /* 0x3114 */
    int unk3118;                        /* 0x3118 */
    void *face;                         /* 0x311c */
    int unk3120;                        /* 0x3120 */
    Camera *view;                       /* 0x3124 */
    Camera *camera[HISTORY_PLAYERS];    /* 0x3128 */
    HistoryPage();
    virtual void v0();
};

extern "C" {
extern const char DAT_003abc94[];
extern const char *DAT_003aaf48[];
extern SpriteDef DAT_003ab5c0[];
extern int DAT_003abc20[];
extern int DAT_003abc88[];
extern const float DAT_003abc8c, DAT_003abc90;
extern const Mat4 DAT_002cc260;
extern void *DAT_003e1a08;
extern Camera *DAT_003da704;
void FUN_00109a44(HistoryPage *, const char *, int);
void FUN_00108e6c(HistoryPage *, float);
void FUN_00108dac(HistoryPage *);
Widget *FUN_00109304(HistoryPage *, const char *, int);
Sprite *FUN_00108124(Widget *, const char *);
void FUN_00105570(Sprite *, short);
void *FUN_0008f108(void *, int);
void FUN_0005c700(Camera *, Camera *);
void FUN_0005d42c(Camera *, int, const Vec4 *);
void FUN_0005d4fc(Camera *, int, const Vec4 *);
void FUN_0005c8e0(Camera *);
}

/* Builds the page: loads its layout, collects the sprites and texts of the head and of the five rows, and creates the
   cameras of the players' pictures. */
HistoryPage::HistoryPage()
{
    unk54[0] = 4;
    unk54[1] = 4;
    unk54[2] = 4;
    FUN_00109a44(this, DAT_003abc94, 0);
    FUN_00108e6c(this, 1000.0f);
    for (int i = 0; i < HISTORY_LAYERS; i++) {
        (layer[i] = FUN_00109304(this, DAT_003aaf48[i], 0))->SetPriority(-6144);
    }
    for (int i = 0; i < HISTORY_SPRITES; i++) {
        Sprite *s = FUN_00108124(layer[DAT_003ab5c0[i].group], DAT_003ab5c0[i].name);
        sprite[i] = s;
        DAT_003ab5c0[i].tile = s->tile;
    }
    for (int i = 0; i < HISTORY_CELLS; i++) {
        head[i] = sprite[DAT_003abc20[i]]->text;
        head[i]->SetPriority(-5904);
    }
    pages = sprite[104]->text;
    title = sprite[0]->text;
    title->SetPriority(-16);
    title->Rewind();
    text[0][0].unk0 = 0;
    for (int r = 0; r < HISTORY_ROWS; r++) {
        for (int i = 0; i < HISTORY_LAYERS; i++) {
            if (i > 0 && i <= 3) {
                Widget *w = FUN_00109304(this, DAT_003aaf48[i], r);
                rowLayer[r][i] = w;
                w->y = (float)(r * ROW_HEIGHT);
                rowLayer[r][i]->SetPriority(-6144);
            } else {
                rowLayer[r][i] = 0;
            }
        }
        for (int i = 0; i < HISTORY_SPRITES; i++) {
            if (i > 0 && i <= 101 && rowLayer[r][DAT_003ab5c0[i].group] != 0)
                match[r][i] = FUN_00108124(rowLayer[r][DAT_003ab5c0[i].group], DAT_003ab5c0[i].name);
            else
                match[r][i] = 0;
        }
        for (int i = 0; i < HISTORY_CELLS; i++) {
            Sprite *s = match[r][DAT_003abc20[i]];
            if (s != 0) {
                Widget *w = s->text;
                cell[r][i] = w;
                w->SetPriority(-5904);
                cell[r][i]->SetColor(0x80000000);
            } else {
                cell[r][i] = 0;
            }
        }
        for (int i = 0; i < HISTORY_NOTES; i++) {
            note[r][i] = match[r][DAT_003abc88[i]]->text;
            note[r][i]->SetPriority(-5904);
        }
    }
    FUN_00108dac(this);
    for (int i = 0; i < 2; i++) {
        FUN_00105570(sprite[110 + i], -15);
        FUN_00105570(sprite[108 + i], -15);
        head[20 + i]->SetPriority(-15);
    }
    for (int i = 0; i < HISTORY_PLAYERS; i++) {
        FUN_00105570(sprite[124 + i], -15);
        FUN_00105570(sprite[120 + i], -15);
        head[22 + i]->SetPriority(-15);
    }
    unk30c0 = 0;
    side = 0;
    open = 0;
    unk30c6 = 0;
    cursor = 0;
    top = 0;
    rows = HISTORY_ROWS;
    pages->SetPages(HISTORY_ROWS, HISTORY_ROWS);
    pages->unke0 = 0;
    unk30d4[0] = 0;
    unk30d4[1] = 0;
    unk30d4[2] = 0;
    unk30d4[3] = 0;
    for (int i = 0; i < 2; i++)
        list[i].shrink(list[i].size, Alloc());
    item[0] = 0;
    item[1] = 0;
    item[2] = 0;
    item[3] = 0;
    unk3114 = 0;
    unk3118 = 0;
    unk30e4 = 0;
    unk30e8 = 0;
    face = 0;
    unk3120 = 1;
    if (DAT_003e1a08 != 0)
        face = FUN_0008f108(DAT_003e1a08, 0);
    view = NewCamera();
    FUN_0005c700(view, DAT_003da704);
    Vec4 up = DAT_002cc260.r1;
    Vec4 target = DAT_002cc260.r2;
    Vec4 eye = DAT_002cc260.r3;
    view->SetEye(eye);
    view->SetTarget(target);
    view->SetUp(up);
    view->SetFov(DAT_003abc8c);
    view->SetFar(0xf100);
    view->SetNear(0xfff0);
    view->SetAspect(DAT_003abc90);
    view->SetPlane(10.0f);
    Vec4 dir(0.0f, 0.0f, 1.0f, 0.0f);
    FUN_0005d42c(view, 1, &dir);
    Vec4 color(1.0f, 1.0f, 1.0f, 1.0f);
    FUN_0005d4fc(view, 1, &color);    FUN_0005c8e0(view);
    for (int i = 0; i < HISTORY_PLAYERS; i++) {
        camera[i] = NewCamera();
        FUN_0005c700(camera[i], view);
    }
    view->SetFov(64.0f);
    view->SetAspect(0.1f);
    FUN_0005c8e0(view);
}
