/* HSTMATCH module=hstp_trans_main.prx start=0x0023e834 end=0x0023faf4 symbol=FUN_0023e834 lang=c++ rodata=0x002da15c data=0x0039be5c */
/* Reconstruction by an AI agent: port of option_rows_enter_0022e734.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Opens the option screen: puts the cursor on the first row, builds each row's list of values and of the texts shown for
   them (leaving out what the save has not opened yet) and sets every row to the value in the save. */
struct Tag {};

struct IntList {
    int *data;
    unsigned size;
    unsigned cap;
};

/* Node of the screen with its place. */
struct Node {
    char pad00[0x60];
    float x;                /* 0x60 */
    float y;                /* 0x64 */
};

struct RowPanel {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void Rebuild();
    char pad004[0x11c - 4];
    short left;             /* 0x11c */
    short top;              /* 0x11e */
    char pad120[0x12c - 0x120];
    unsigned char unk12c;   /* 0x12c */
    void SetOffset(short x, short y) { left = x; top = y; }
};

struct HelpLine;

struct VoiceTest {
    char pad00[5];
    unsigned char on;       /* 0x05 */
};

/* Settings in the save. */
struct Settings {
    unsigned char unk000;
    char pad001[3];
    int unk004;
    char pad008[4];
    int unk00c;
    char pad010[0xe2 - 0x10];
    unsigned char unk0e2;
    char pad0e3[0x110 - 0xe3];
    unsigned char opened[2];    /* 0x110 */
    unsigned char named[14];    /* 0x112 */
    char pad120[0x130 - 0x120];
    unsigned char unk130;
    char pad131[3];
    int unk134;
    int unk138;
    unsigned char unk13c;
    char pad13d[3];
    int unk140;
    bool IsNamed(int i) const { return named[i] ? true : false; }
    bool IsUnnamed(int i) const { return !IsNamed(i); }
};

struct SaveData {
    char pad00000[0x86a9c];
    Settings settings;          /* 0x86a9c */
};

enum {
    ROW_COUNT = 15,
    ROW_SOUND = 4,
    SOUND_COUNT = 224,
    ITEM_COUNT = 37,
    COURT_COUNT = 23,
    COURT_FIRST_EXTRA = 15,
    HELP_BANK = 18,
    HELP_GROUP = 19
};

/* The object of hst/option_rows.h, with all fifteen rows. */
struct OptionScreen {
    virtual void d0();
    virtual void d1();
    virtual void Refresh();
    char pad004[0x54 - 4];
    unsigned char shortList;            /* 0x054 */
    char pad055[0xa0 - 0x55];
    unsigned char hasSound;             /* 0x0a0 */
    char pad0a1[0xbc - 0xa1];
    Node *list;                         /* 0x0bc */
    Node *title;                        /* 0x0c0 */
    char pad0c4[0x210 - 0xc4];
    RowPanel *panel;                    /* 0x210 */
    HelpLine *help;                     /* 0x214 */
    char pad218[0x21c - 0x218];
    VoiceTest *sound;                   /* 0x21c */
    char pad220[4];
    int shown;                          /* 0x224 */
    int cursor;                         /* 0x228 */
    int repeat[6];                      /* 0x22c */
    int value[ROW_COUNT];               /* 0x244 */
    unsigned char enabled[ROW_COUNT];   /* 0x280 */
    char pad28f;
    IntList values[ROW_COUNT];          /* 0x290 */
    IntList choices[ROW_COUNT];         /* 0x344 */
    int top;                            /* 0x3f8 */
    int unk3fc;
    int unk400;
};

extern "C" {
extern SaveData *DAT_003ea8e8;
extern unsigned DAT_003e9738;
extern const float DAT_003f3684;
extern const float DAT_003f3688;
extern float DAT_0039bd6c;
extern const int DAT_0039bc40[];
extern const int DAT_0039bc88[];
extern int DAT_003f3648[];
void FUN_00111aa4(RowPanel *, int, int);
void FUN_00108dac(OptionScreen *);
void FUN_00108e6c(HelpLine *, float);
void FUN_0011988c(HelpLine *, const char *, int);
const char *FUN_0020d1e0(int, int, int);
void FUN_0005505c(IntList *, const int *, Tag);
void FUN_00169698(unsigned);
int FUN_00169714(unsigned, int);
int FUN_0016a3c0(VoiceTest *, int, int);
int FUN_0023ba3c(int, int, int);
}

static inline void Append(IntList &list, const int &value, Tag)
{
    if (list.size < list.cap) {
        list.size++;
        list.data[list.size - 1] = value;
    } else {
        FUN_0005505c(&list, &value, Tag());
    }
}

static inline void PushBack(IntList &list, const int &value)
{
    Append(list, value, Tag());
}

static inline void Cut(IntList &list, int count, Tag)
{
    list.size -= count;
}

static inline void Clear(IntList &list)
{
    Cut(list, list.size, Tag());
}

static inline unsigned char IsCourtOpen(int court)
{
    if (court == 0 || court == 1 || court == COURT_FIRST_EXTRA)
        return 1;
    if (court < COURT_FIRST_EXTRA)
        return FUN_0023ba3c(9, court, 0);
    return FUN_0023ba3c(10, DAT_0039bc88[court - COURT_FIRST_EXTRA], 0);
}

/* The text of the choice; one less for the first of a pair that has no name of its own yet. */
static inline int TextOf(const Settings *settings, const int *text, int i, int set)
{
    bool unnamed = false;
    if (i % 2 == 0) {
        if (settings->IsUnnamed(set))
            unnamed = true;
    }
    return text[i] - unnamed;
}

static inline void StepSound(OptionScreen *self, int step)
{
    self->value[ROW_SOUND] += step;
    self->value[ROW_SOUND] = FUN_0016a3c0(self->sound, self->value[ROW_SOUND], 0);
}

extern "C" void FUN_0023e834(OptionScreen *self)
{
    Settings *settings = &DAT_003ea8e8->settings;
    if (settings->named[1])
        settings->unk0e2 = 1;
    self->shown = 0;
    self->cursor = 0;
    self->repeat[0] = 0;
    self->repeat[1] = 0;
    self->repeat[2] = 0;
    self->repeat[3] = 0;
    self->repeat[4] = 0;
    self->repeat[5] = 0;
    self->panel->Rebuild();
    FUN_00111aa4(self->panel, self->shown, 2);
    self->panel->unk12c = 0;
    float x = DAT_003f3684;
    self->title->x = x;
    float y = DAT_003f3688;
    self->title->y = y;
    if (self->shortList) {
        float down = DAT_0039bd6c;
        self->panel->SetOffset(0, (short)down);
        self->list->x = x;
        self->list->y = y + down;
        FUN_00108dac(self);
    } else {
        self->panel->SetOffset(-50, 0);
        self->list->x = x - 50.0f;
        self->list->y = y;
        FUN_00108dac(self);
    }
    if (self->help != 0) {
        FUN_00108e6c(self->help, 100000.0f);
        FUN_0011988c(self->help, FUN_0020d1e0(HELP_BANK, HELP_GROUP, DAT_0039bc40[self->cursor]), 0);
    }
    for (int i = 0; i < ROW_COUNT; i++)
        self->enabled[i] = 1;

    for (int row = 0; row < ROW_COUNT; row++) {
        Clear(self->values[row]);
        Clear(self->choices[row]);
        switch (row) {
        case 0:
            DAT_003f3648[row] = settings->unk000;
            break;
        case 2:
            DAT_003f3648[row] = settings->unk140;
            break;
        case 13:
            DAT_003f3648[row] = settings->unk130;
            self->enabled[row] = 0;
            break;
        case 1:
            DAT_003f3648[row] = settings->unk004;
            break;
        case 14:
            DAT_003f3648[row] = settings->unk00c;
            break;
        case 8:
            DAT_003f3648[row] = settings->unk134;
            break;
        case 9:
            DAT_003f3648[row] = 1 - settings->unk138;
            break;
        }
        switch (row) {
        case 2:
            PushBack(self->values[row], 0);
            PushBack(self->values[row], 1);
            PushBack(self->values[row], 2);
            PushBack(self->choices[row], 22);
            PushBack(self->choices[row], 23);
            PushBack(self->choices[row], 24);
            break;
        case 0:
        case 13:
            PushBack(self->values[row], 0);
            PushBack(self->values[row], 1);
            PushBack(self->choices[row], 1);
            PushBack(self->choices[row], 0);
            break;
        case 1:
            PushBack(self->values[row], 0);
            PushBack(self->values[row], 1);
            PushBack(self->values[row], 2);
            PushBack(self->choices[row], 1);
            PushBack(self->choices[row], 2);
            PushBack(self->choices[row], 3);
            break;
        case 14:
            PushBack(self->values[row], 0);
            PushBack(self->values[row], 1);
            PushBack(self->choices[row], 6);
            PushBack(self->choices[row], 7);
            break;
        case ROW_SOUND:
            self->enabled[row] = 0;
            if (DAT_003e9738 != 0)
                FUN_00169698(DAT_003e9738);
            for (int i = 0; i < SOUND_COUNT; i++) {
                PushBack(self->values[row], i + 1);
                PushBack(self->choices[row], i + 1);
                if (DAT_003e9738 != 0 && FUN_00169714(DAT_003e9738, i))
                    self->enabled[row] = 1;
            }
            if (self->enabled[row]) {
                self->hasSound = 1;
                self->value[ROW_SOUND] = 0;
                StepSound(self, 1);
                int first = self->value[ROW_SOUND];
                StepSound(self, -1);
                DAT_003f3648[ROW_SOUND] = self->value[ROW_SOUND];
                if (first == self->value[ROW_SOUND])
                    self->hasSound = 0;
                self->sound->on = self->hasSound;
            }
            break;
        case 6:
            self->enabled[row] = 0;
            for (int i = 0; (unsigned)i < ITEM_COUNT; i++) {
                if (FUN_0023ba3c(8, 0, 0)) {
                    PushBack(self->values[row], i + 1);
                    PushBack(self->choices[row], i + 1);
                    self->enabled[row] = 1;
                }
            }
            break;
        case 5:
            self->enabled[row] = 0;
            for (int court = 0; court < COURT_COUNT; court++) {
                if (IsCourtOpen(court)) {
                    PushBack(self->values[row], court);
                    PushBack(self->choices[row], court);
                    self->enabled[row] = 1;
                }
            }
            break;
        case 7: {
            self->enabled[row] = 0;
            int text[4] = { 5, 6, 8, 9 };
            int kind[4] = { 0, 2, 1, 3 };
            for (int i = 0; (unsigned)i < 4; i++) {
                int set = kind[i];
                if (i <= 0 || settings->opened[set]) {
                    PushBack(self->values[row], i);
                    PushBack(self->choices[row], TextOf(settings, text, i, set));
                    self->enabled[row] = 1;
                }
            }
            break;
        }
        case 8:
            PushBack(self->values[row], 0);
            PushBack(self->values[row], 1);
            PushBack(self->values[row], 2);
            PushBack(self->choices[row], 10);
            PushBack(self->choices[row], 11);
            PushBack(self->choices[row], 12);
            break;
        case 9:
            self->enabled[row] = 0;
            PushBack(self->values[row], 0);
            PushBack(self->choices[row], 1);
            if (settings->unk13c) {
                PushBack(self->values[row], 1);
                PushBack(self->choices[row], 0);
                self->enabled[row] = 1;
            }
            break;
        case 3:
            PushBack(self->values[row], 0);
            PushBack(self->choices[row], 2);
            break;
        default:
            PushBack(self->values[row], 0);
            PushBack(self->choices[row], 16);
            break;
        }
    }
    for (int i = 0; i < ROW_COUNT; i++)
        self->value[i] = DAT_003f3648[i];
    self->top = 0;
    self->unk3fc = 0;
    self->unk400 = 0;
    self->Refresh();
}
