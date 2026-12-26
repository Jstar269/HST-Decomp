/* HSTMATCH module=EBOOT.BIN start=0x002a03c0 end=0x002a0b30 symbol=FUN_002a03c0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

struct Mat4;
struct Settings;
struct CsvReader;
struct PaneGroup;
struct WordTable;
struct LobbyPane;
struct LobbyModels;

void *operator new(unsigned int);

/* Csv file kept on the stack while its rows are read. */
struct CsvFile {
    int unk[4];
    CsvFile();
    ~CsvFile();
};

/* Text widget of the speech balloon. */
struct BalloonText {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void SetDepth(float);
    char pad04[0x60 - 4];
    float x; /* 0x60 */
    float y; /* 0x64 */
};

struct Pane {
    char pad00[0x60];
    float x; /* 0x60 */
    float y; /* 0x64 */
};

struct PaneItem;
struct Frame;

/* Small string buffer behind the balloon's fields. */
struct TextBlock {
    char pad000[0x110];
};

extern "C" {
extern char DAT_00309e9c[], DAT_00309ec0[];
extern const char *DAT_003005ac[];
extern const Mat4 DAT_002bc410;
extern Settings *DAT_003386c8;
extern int DAT_003417a4;
extern void *DAT_00310fc4;
extern const char DAT_0030067c[], DAT_003006ac[], DAT_003006d8[], DAT_003006f4[];
extern const char DAT_002cc298[], DAT_002cc284[], DAT_002cc270[], DAT_002cc25c[], DAT_002cc248[];
extern const char DAT_002cc218[], DAT_002cc20c[], DAT_002cc204[], DAT_002cc1f4[], DAT_002cc1ec[], DAT_002cc1e0[], DAT_002cc1d4[];
extern const char DAT_002cc1a4[], DAT_002cc184[];
void FUN_00102e38(void *);
void FUN_002a0e58(TextBlock *);
CsvReader *FUN_0008d9a0(Settings *);
float FUN_000657e4(CsvReader *, const char *, int);
int FUN_00065740(CsvReader *, const char *, int);
void FUN_00104118(void *, const char *, int);
PaneGroup *FUN_001d6304(void *, const char *, int);
PaneItem *FUN_001d6280(PaneGroup *, const char *);
void FUN_002a0e4c(PaneItem *, BalloonText **);
void FUN_002a0e40(PaneItem *, Frame **);
void FUN_002a0e34(PaneItem *, Pane **);
void FUN_0010e5b8(Frame *, short, short, short, short, short, short, int);
void FUN_002a0e08(BalloonText *, u8);
void FUN_002a0df4(BalloonText *, short, short, short, short);
void FUN_002a0d88(BalloonText *, float, float, int);
void FUN_002a0d7c(BalloonText *, float, float);
void FUN_002a0c60(BalloonText *, unsigned);
void FUN_00042ff4(void *, float);
void FUN_001d764c(PaneItem *, short, short);
Pane *FUN_001d1f80(void *, int);
void FUN_002a0b84(void *, int);
void FUN_000649c0(CsvFile *);
void FUN_00064a08(CsvFile *, int);
void FUN_00064bf4(CsvFile *, const char *, int, const char *);
int FUN_000650e0(CsvFile *);
int FUN_00065104(CsvFile *, int, int);
char *FUN_0006517c(CsvFile *, int, int);
void *FUN_00000a90(unsigned);
void *FUN_000114c0(void *, int, unsigned);
WordTable *FUN_0018c9f4(int);
int FUN_002a0b78(WordTable *);
int FUN_002a0b5c(WordTable *, int);
const char *FUN_0018f1ac(WordTable *, int, int);
void FUN_002a0b30(const char *, ...);
LobbyPane *FUN_0021bb04(LobbyPane *, int);
LobbyModels *FUN_002215b8(LobbyModels *);
void *FUN_00000bcc(unsigned);
}

inline CsvFile::CsvFile() { FUN_000649c0(this); }
inline CsvFile::~CsvFile() { FUN_00064a08(this, -1); }

/* Speech balloon of the menu character. */
struct Balloon {
    char *vtable;
    char pad04[0x5c - 4];
    BalloonText *text;   /* 0x5c */
    Frame *frame;        /* 0x60 */
    Pane *circle;        /* 0x64 */
    PaneItem *tail;      /* 0x68 */
    PaneItem *lead;      /* 0x6c */
    u8 unk70;            /* 0x70 */
    char pad71[3];
    TextBlock block;     /* 0x74 */
    Balloon();
};

inline Balloon::Balloon()
{
    FUN_00102e38(this);
    vtable = DAT_00309ec0;
    FUN_002a0e58(&block);
    CsvReader *csv = FUN_0008d9a0(DAT_003386c8);
    float x = FUN_000657e4(csv, DAT_002cc298, 2);
    float y = FUN_000657e4(csv, DAT_002cc284, 2);
    int width = FUN_00065740(csv, DAT_002cc270, 2);
    int height = FUN_00065740(csv, DAT_002cc25c, 2);
    int leadY = FUN_00065740(csv, DAT_002cc248, 2);
    FUN_00104118(this, DAT_002cc218, 0);
    PaneGroup *group = FUN_001d6304(this, DAT_002cc20c, 0);
    FUN_002a0e4c(FUN_001d6280(group, DAT_002cc204), &text);
    FUN_002a0e40(FUN_001d6280(group, DAT_002cc1f4), &frame);
    FUN_002a0e34(FUN_001d6280(group, DAT_002cc1ec), &circle);
    tail = FUN_001d6280(group, DAT_002cc1e0);
    lead = FUN_001d6280(group, DAT_002cc1d4);
    FUN_0010e5b8(frame, 0, 0, width + 24, height + 24, 0, 0, 9);
    switch (DAT_003417a4) {
    case 9:
        FUN_002a0e08(text, 0);
        FUN_002a0df4(text, 0, 4, width, height + 4);
        FUN_002a0d88(text, 0.75f, 0.75f, 1);
        break;
    case 10:
        FUN_002a0e08(text, 0);
        FUN_002a0df4(text, 0, 0, width, height);
        FUN_002a0d88(text, 0.85f, 0.85f, 1);
        break;
    default:
        FUN_002a0e08(text, 1);
        FUN_002a0df4(text, 0, 24, width, height + 24);
        FUN_002a0d88(text, 1.15f, 1.15f, 1);
        break;
    }
    FUN_002a0d7c(text, 1.0f, 4.0f);
    FUN_002a0c60(text, 0x80151515);
    text->SetDepth(100000.0f);
    text->SetDepth(65535.0f);
    FUN_00042ff4(DAT_00310fc4, 100000.0f);
    FUN_001d764c(tail, width - 64, height + 21);
    FUN_001d764c(lead, width + 22, leadY);
    FUN_001d1f80(this, 0)->x = x;
    FUN_001d1f80(this, 0)->y = y;
    text->y = -9.0f;
    circle->x += 246.0f;
    circle->y += 60.0f;
    unk70 = 0;
    FUN_002a0b84(this, 0);
}

/* One line the character can say. */
struct TalkRow {
    const char *text; /* 0x0 */
    int face;         /* 0x4 */
    int motion;       /* 0x8 */
    int kind;         /* 0xc 0..3: none, I, S, E */
};

struct TalkTable {
    int rowCount;     /* 0x000 */
    TalkRow *rows;    /* 0x004 */
    int groupCount;   /* 0x008 */
    int first[64];    /* 0x00c first row of each group */
};

/* Reads the lines of the character from the csv file and the word table. */
static inline TalkTable *NewTalkTable()
{
    TalkTable *t;
    if ((t = (TalkTable *)FUN_00000bcc(sizeof(TalkTable))) != 0) {
        CsvFile csv;
        FUN_00064bf4(&csv, DAT_002cc1a4, 0, DAT_003006f4);
        t->rowCount = FUN_000650e0(&csv);
        t->rows = (TalkRow *)FUN_00000a90(t->rowCount * sizeof(TalkRow));
        FUN_000114c0(t->rows, 0, t->rowCount * sizeof(TalkRow));
        WordTable *words = FUN_0018c9f4(20);
        t->groupCount = FUN_002a0b78(words);
        int count = 0;
        for (int i = 0; i < t->groupCount; i++) {
            t->first[i] = count;
            count += FUN_002a0b5c(words, i);
        }
        t->first[t->groupCount] = count;
        FUN_002a0b30(DAT_002cc184, count, t->rowCount);
        int row = 0;
        for (int i = 0; i < t->groupCount; i++) {
            for (int j = 0; j < FUN_002a0b5c(words, i); j++) {
                TalkRow *talk = &t->rows[row];
                talk->text = FUN_0018f1ac(words, i, j);
                talk->motion = FUN_00065104(&csv, row, 1);
                talk->face = FUN_00065104(&csv, row, 2);
                char *kind = FUN_0006517c(&csv, row, 3);
                if (kind == 0)
                    talk->kind = 0;
                else if (*kind == 'I')
                    talk->kind = 1;
                else if (*kind == 'S')
                    talk->kind = 2;
                else if (*kind == 'E')
                    talk->kind = 3;
                row++;
            }
        }
    }
    return t;
}

struct TalkState {
    char unk[0x3c];
};

struct LobbyPane {
    char pad00[0xe8];
};

struct LobbyModels {
    char pad00[0x78];
};

struct LobbyView {
    LobbyPane *pane;     /* 0x0 */
    LobbyModels *models; /* 0x4 */
    int unk8;            /* 0x8 */
};

static inline TalkState *NewTalkState()
{
    TalkState *talk = (TalkState *)FUN_00000bcc(sizeof(TalkState));
    if (talk)
        FUN_000114c0(talk, 0, sizeof(TalkState));
    return talk;
}

static inline LobbyView *NewLobbyView()
{
    LobbyView *view = (LobbyView *)FUN_00000bcc(sizeof(LobbyView));
    if (view) {
        LobbyPane *pane = (LobbyPane *)FUN_00000bcc(sizeof(LobbyPane));
        if (pane)
            pane = FUN_0021bb04(pane, 0);
        view->pane = pane;
        LobbyModels *models = (LobbyModels *)FUN_00000bcc(sizeof(LobbyModels));
        if (models)
            models = FUN_002215b8(models);
        view->models = models;
        view->unk8 = 0;
    }
    return view;
}

/* Animated character of the main menu; the constructor sets the vtable pointer itself. */
struct MenuLady {
    virtual void d0();
    virtual void d1();
    virtual void Load(const char *model, const char *folder, int, int, int, int);
    char pad004[0x1b0 - 4];
    int unk1b0[6];       /* 0x1b0 */
    Balloon *balloon;    /* 0x1c8 */
    TalkTable *talk;     /* 0x1cc */
    TalkState *talkState; /* 0x1d0 */
    LobbyView *view;     /* 0x1d4 */
    int unk1d8;          /* 0x1d8 */
    int mode;            /* 0x1dc */
    int state;           /* 0x1e0 */
    u8 flagA;            /* 0x1e4 */
    u8 flagB;            /* 0x1e5 */
    char pad1e6[0x1ec - 0x1e6];
    int unk1ec;          /* 0x1ec */
    int unk1f0;          /* 0x1f0 */
    int unk1f4;          /* 0x1f4 */
};

#define MENU_LADY_MOTIONS 43

extern "C" {
void FUN_00056b98(MenuLady *);
int FUN_0022c988(int);
void FUN_000573a0(MenuLady *, int, const char *, int, int);
void FUN_00055044(MenuLady *, const Mat4 *);
void FUN_002a165c(MenuLady *, int);
void FUN_002a1738(MenuLady *, int);
void FUN_002a105c(MenuLady *);
void FUN_002a10a0(MenuLady *);
}

/* Builds the menu character: model and motions, speech balloon, lines, and the lobby pane with its models. */
extern "C" MenuLady *FUN_002a03c0(MenuLady *self)
{
    FUN_00056b98(self);
    *(char **)self = DAT_00309e9c;
    self->unk1b0[0] = 0;
    self->unk1b0[1] = 0;
    self->unk1b0[2] = 0;
    self->unk1b0[3] = 0;
    self->unk1b0[4] = 0;
    self->unk1b0[5] = 0;
    self->balloon = 0;
    self->talk = 0;
    self->talkState = 0;
    self->unk1d8 = 0;
    self->mode = 0;
    self->state = -1;
    self->flagA = 0;
    self->flagB = 0;
    self->unk1ec = -1;
    self->unk1f0 = 0;
    self->unk1f4 = 12;
    self->Load((u8)FUN_0022c988(8) ? DAT_0030067c : DAT_003006ac, DAT_003006d8, 0, 0, 0, 3);
    for (unsigned i = 0; i < MENU_LADY_MOTIONS; i++)
        FUN_000573a0(self, i, DAT_003005ac[i], 0, 0);
    FUN_00055044(self, &DAT_002bc410);
    FUN_002a165c(self, 0);
    FUN_002a1738(self, 0);
    self->balloon = new Balloon;
    self->talk = NewTalkTable();
    self->talkState = NewTalkState();
    self->view = NewLobbyView();
    FUN_002a105c(self);
    FUN_002a10a0(self);
    return self;
}
