/* HSTMATCH module=hstp_trans_main.prx start=0x002af768 end=0x002aff3c symbol=FUN_002af768 lang=c++ */
/* Reconstruction by an AI agent: port of menu_lady_ctor_002a03c0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern char DAT_003b3168[], DAT_003b318c[];
extern const char *DAT_003a95dc[];
extern const Mat4 DAT_002cc260;
extern Settings *DAT_003e1a08;
extern int DAT_003eaae0;
extern void *DAT_003ba2c4;
extern const char DAT_003a96ac[], DAT_003a96dc[], DAT_003a9708[], DAT_003a9724[];
extern const char DAT_002dc584[], DAT_002dc570[], DAT_002dc55c[], DAT_002dc548[], DAT_002dc534[];
extern const char DAT_002dc504[], DAT_002dc4f8[], DAT_002dc4f0[], DAT_002dc4e0[], DAT_002dc4d8[], DAT_002dc4cc[], DAT_002dc4c0[];
extern const char DAT_002dc300[], DAT_002dc278[], DAT_002dc2d4[], DAT_002dc2a8[], DAT_002dc298[], DAT_002dc24c[], DAT_002dc234[], DAT_002dc224[];
void FUN_0010873c(void *);
void FUN_002b0264(TextBlock *);
CsvReader *FUN_0008f17c(Settings *);
float FUN_00066bb0(CsvReader *, const char *, int);
int FUN_00066a84(CsvReader *, const char *, int);
void FUN_00109a44(void *, const char *, int);
PaneGroup *FUN_001e40f4(void *, const char *, int);
PaneItem *FUN_001e4070(PaneGroup *, const char *);
void FUN_002b0258(PaneItem *, BalloonText **);
void FUN_002b024c(PaneItem *, Frame **);
void FUN_002b0240(PaneItem *, Pane **);
void FUN_001151c4(Frame *, short, short, short, short, short, short, int);
void FUN_002b0214(BalloonText *, u8);
void FUN_002b0200(BalloonText *, short, short, short, short);
void FUN_002b0194(BalloonText *, float, float, int);
void FUN_002b0188(BalloonText *, float, float);
void FUN_002b006c(BalloonText *, unsigned);
void FUN_000430d8(void *, float);
void FUN_0011be94(PaneItem *, short, short);
Pane *FUN_001dfd84(void *, int);
void FUN_002aff90(void *, int);
void FUN_00065884(CsvFile *);
void FUN_000658cc(CsvFile *, int);
void FUN_00065ab8(CsvFile *, const char *, int, const char *);
int FUN_00065fa4(CsvFile *);
int FUN_00066038(CsvFile *, int, int);
char *FUN_000661a8(CsvFile *, int, int);
void *FUN_00000a90(unsigned);
void *FUN_000114c0(void *, int, unsigned);
WordTable *FUN_001991d4(int);
int FUN_002aff84(WordTable *);
int FUN_002aff3c(WordTable *, int);
const char *FUN_0019b98c(WordTable *, int, int);
void FUN_002aff58(const char *, ...);
LobbyPane *FUN_0022b078(LobbyPane *, int);
LobbyModels *FUN_00230b2c(LobbyModels *);
void *FUN_00000bcc(unsigned);
}

inline CsvFile::CsvFile() { FUN_00065884(this); }
inline CsvFile::~CsvFile() { FUN_000658cc(this, -1); }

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
    FUN_0010873c(this);
    vtable = DAT_003b318c;
    FUN_002b0264(&block);
    CsvReader *csv = FUN_0008f17c(DAT_003e1a08);
    float x = FUN_00066bb0(csv, DAT_002dc584, 2);
    float y = FUN_00066bb0(csv, DAT_002dc570, 2);
    int width = FUN_00066a84(csv, DAT_002dc55c, 2);
    int height = FUN_00066a84(csv, DAT_002dc548, 2);
    int leadY = FUN_00066a84(csv, DAT_002dc534, 2);
    FUN_00109a44(this, DAT_002dc504, 0);
    PaneGroup *group = FUN_001e40f4(this, DAT_002dc4f8, 0);
    FUN_002b0258(FUN_001e4070(group, DAT_002dc4f0), &text);
    FUN_002b024c(FUN_001e4070(group, DAT_002dc4e0), &frame);
    FUN_002b0240(FUN_001e4070(group, DAT_002dc4d8), &circle);
    tail = FUN_001e4070(group, DAT_002dc4cc);
    lead = FUN_001e4070(group, DAT_002dc4c0);
    FUN_001151c4(frame, 0, 0, width + 24, height + 24, 0, 0, 9);
    switch (DAT_003eaae0) {
    case 9:
        FUN_002b0214(text, 0);
        FUN_002b0200(text, 0, 4, width, height + 4);
        FUN_002b0194(text, 0.75f, 0.75f, 1);
        break;
    case 10:
        FUN_002b0214(text, 0);
        FUN_002b0200(text, 0, 0, width, height);
        FUN_002b0194(text, 0.85f, 0.85f, 1);
        break;
    default:
        FUN_002b0214(text, 1);
        FUN_002b0200(text, 0, 24, width, height + 24);
        FUN_002b0194(text, 1.15f, 1.15f, 1);
        break;
    }
    FUN_002b0188(text, 1.0f, 4.0f);
    FUN_002b006c(text, 0x80151515);
    text->SetDepth(100000.0f);
    text->SetDepth(65535.0f);
    FUN_000430d8(DAT_003ba2c4, 100000.0f);
    FUN_0011be94(tail, width - 64, height + 21);
    FUN_0011be94(lead, width + 22, leadY);
    FUN_001dfd84(this, 0)->x = x;
    FUN_001dfd84(this, 0)->y = y;
    text->y = -9.0f;
    circle->x += 246.0f;
    circle->y += 60.0f;
    unk70 = 0;
    FUN_002aff90(this, 0);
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
        FUN_00065ab8(&csv, DAT_002dc300, 0, DAT_003a9724);
        t->rowCount = FUN_00065fa4(&csv);
        t->rows = (TalkRow *)FUN_00000a90(t->rowCount * sizeof(TalkRow));
        FUN_000114c0(t->rows, 0, t->rowCount * sizeof(TalkRow));
        WordTable *words = FUN_001991d4(20);
        t->groupCount = FUN_002aff84(words);
        if (!(t->groupCount + 1 < sizeof(t->first) / sizeof(t->first[0]))) {
            FUN_002aff58(DAT_002dc2d4, DAT_002dc2a8, DAT_002dc298, 528);
            for (;;) {}
        }
        int count = 0;
        for (int i = 0; i < t->groupCount; i++) {
            t->first[i] = count;
            count += FUN_002aff3c(words, i);
        }
        t->first[t->groupCount] = count;
        FUN_002aff58(DAT_002dc278, count, t->rowCount);
        if (!(count == t->rowCount)) {
            FUN_002aff58(DAT_002dc24c, DAT_002dc234, DAT_002dc224, 537);
            for (;;) {}
        }
        int row = 0;
        for (int i = 0; i < t->groupCount; i++) {
            for (int j = 0; j < FUN_002aff3c(words, i); j++) {
                TalkRow *talk = &t->rows[row];
                talk->text = FUN_0019b98c(words, i, j);
                talk->motion = FUN_00066038(&csv, row, 1);
                talk->face = FUN_00066038(&csv, row, 2);
                char *kind = FUN_000661a8(&csv, row, 3);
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
            pane = FUN_0022b078(pane, 0);
        view->pane = pane;
        LobbyModels *models = (LobbyModels *)FUN_00000bcc(sizeof(LobbyModels));
        if (models)
            models = FUN_00230b2c(models);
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
void FUN_000577ec(MenuLady *);
int FUN_0023c5e0(int);
void FUN_00057ff4(MenuLady *, int, const char *, int, int);
void FUN_00055b64(MenuLady *, const Mat4 *);
void FUN_002b0a68(MenuLady *, int);
void FUN_002b0b44(MenuLady *, int);
void FUN_002b0468(MenuLady *);
void FUN_002b04ac(MenuLady *);
}

/* Builds the menu character: model and motions, speech balloon, lines, and the lobby pane with its models. */
extern "C" MenuLady *FUN_002af768(MenuLady *self)
{
    FUN_000577ec(self);
    *(char **)self = DAT_003b3168;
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
    self->Load((u8)FUN_0023c5e0(8) ? DAT_003a96ac : DAT_003a96dc, DAT_003a9708, 0, 0, 0, 3);
    for (unsigned i = 0; i < MENU_LADY_MOTIONS; i++)
        FUN_00057ff4(self, i, DAT_003a95dc[i], 0, 0);
    FUN_00055b64(self, &DAT_002cc260);
    FUN_002b0a68(self, 0);
    FUN_002b0b44(self, 0);
    self->balloon = new Balloon;
    self->talk = NewTalkTable();
    self->talkState = NewTalkState();
    self->view = NewLobbyView();
    FUN_002b0468(self);
    FUN_002b04ac(self);
    return self;
}
