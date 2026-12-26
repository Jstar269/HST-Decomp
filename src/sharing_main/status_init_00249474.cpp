/* HSTMATCH module=hstp_trans_main.prx start=0x00249474 end=0x00249790 symbol=FUN_00249474 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/status_init_002392dc.cpp); exact match verified; names and types await human review. */
/* Status screen: load its parameter tables and build the lists of characters, unlocked items and sort keys. */
struct Tag {};

struct CharacterRecord {
    unsigned char state;      /* 0x00 */
    char pad01[0x38 - 1];
};

struct SaveData {
    int unk00;
    CharacterRecord characters[15];   /* 0x04 */
    CharacterRecord *Record(int i)
    {
        if (i >= 0 && i < 15)
            return &characters[i];
        return 0;
    }
};

struct Character {
    char pad00[0x2c];
    bool hidden;              /* 0x2c */
};

struct Row {
    CharacterRecord *record;
    int character;
};

struct Csv { int unk00[12]; };

struct IntVector;
struct RowVector;

extern "C" {
extern const char DAT_0039dc90[];     /* "Status" */
extern const char DAT_0039dc98[];     /* "menu/status_01.xb" */
extern const char DAT_0039dcac[];     /* "data/menu/status/status_param.csv" */
extern const char DAT_0039dcd0[];     /* "data/menu/status/status_param_color.csv" */
extern const char DAT_0039dcf8[];     /* "data/menu/status/status_param_scroll.csv" */
extern const char DAT_0039dd28[];     /* "data/menu/status/sort.csv" */
extern const char DAT_0039dd24[];     /* "," */
extern const int DAT_0039dc88;
extern const int DAT_0039dc8c;
extern char DAT_003b7ebc[];
extern char DAT_003eaad8[];
extern SaveData *DAT_003eb004;
void FUN_00000020(const char *);
void FUN_00000028(void);
void FUN_0001c5f4(void *, const char *);
void FUN_0001c73c(void *);
void FUN_0018753c(void *, void *, const char *, int);
void FUN_00187954(void *, void *, const char *, int);
void FUN_00066260(Csv *, const char *, int, int, const char *);
int FUN_00066038(Csv *, int, int);
void FUN_001c16b4(void *, int);
void FUN_001c1f44(void *, int);
void *FUN_000114c0(void *, int, unsigned);
Character *FUN_0019fc84(int);
int FUN_002bc4e4(int);
void FUN_0024b1b8(RowVector *, unsigned, const Row &, Tag);
void FUN_0005505c(IntVector *, const int &, Tag);
void FUN_001b3198(IntVector *, unsigned, const int &, Tag);
void FUN_0024c1d8(void *);
void FUN_0024aac0(int *, int *, Tag);
}

struct RowVector {
    Row *data;
    unsigned size;
    unsigned capacity;
    Row &operator[](unsigned i) { return data[i]; }
    void assign(unsigned n, const Row &x) { Fill(n, x, Tag()); }
    void Fill(unsigned n, const Row &x, Tag) { FUN_0024b1b8(this, n, x, Tag()); }
};

struct IntVector {
    int *data;
    unsigned size;
    unsigned capacity;
    int &operator[](unsigned i) { return data[i]; }
    int &back() { return data[size - 1]; }
    int *begin() { return data; }
    int *end() { return data + size; }
    void assign(unsigned n, const int &x) { Fill(n, x, Tag()); }
    void Fill(unsigned n, const int &x, Tag) { FUN_001b3198(this, n, x, Tag()); }
    void push_back(const int &x)
    {
        if (size < capacity) {
            ++size;
            back() = x;
        } else {
            FUN_0005505c(this, x, Tag());
        }
    }
};

struct Status {
    char pad0000[0x3c];
    int state;                /* 0x003c */
    char pad0040[0x4c - 0x40];
    bool online;              /* 0x004c */
    char pad004d[3];
    char window[0x1818 - 0x50];       /* 0x0050 */
    RowVector rows;           /* 0x1818 */
    int unk1824[2];
    IntVector items;          /* 0x182c */
    IntVector keys;           /* 0x1838 */
    IntVector sorted;         /* 0x1844 */
    int unk1850[2];
    char params[0x30];        /* 0x1858 */
    char colors[0x30];        /* 0x1888 */
    int paramCount;           /* 0x18b8 */
    int colorCounts[6];       /* 0x18bc */
    Csv scroll;               /* 0x18d4 */
    Csv sort;                 /* 0x1904 */
};

static inline void Sort(int *first, int *last, Tag tag = Tag()) { FUN_0024aac0(first, last, Tag()); }

extern "C" int FUN_00249474(Status *self)
{
    FUN_00000020(DAT_0039dc90);
    FUN_0001c5f4(DAT_003b7ebc, DAT_0039dc98);
    FUN_0018753c(&self->paramCount, self->params, DAT_0039dcac, 4);
    FUN_00187954(self->colorCounts, self->colors, DAT_0039dcd0, 24);
    FUN_00066260(&self->scroll, DAT_0039dcf8, 1, 0, DAT_0039dd24);
    FUN_00066260(&self->sort, DAT_0039dd28, 0, 0, DAT_0039dd24);
    if (self->online)
        FUN_001c16b4(DAT_003eaad8, 6);
    FUN_0001c73c(DAT_003b7ebc);
    Row empty;
    FUN_000114c0(&empty, 0, sizeof(empty));
    self->rows.assign(15, empty);
    int n = 0;
    for (int i = 0; i < 15; i++) {
        Character *character = FUN_0019fc84(i);
        CharacterRecord *record = DAT_003eb004->Record(i);
        if (!character->hidden) {
            self->rows[n].record = record;
            self->rows[n].character = i;
            n++;
        } else if (record->state - 4U < 2) {
            self->rows[n].record = record;
            self->rows[n].character = i;
            n++;
        }
    }
    for (int i = 0; i < 40; i++) {
        if (FUN_002bc4e4(i))
            self->items.push_back(i);
    }
    self->keys.assign(40, DAT_0039dc88);
    for (int i = 0; i < 40; i++)
        { int key = FUN_00066038(&self->sort, i + 1, 0); self->keys[i] = key; }
    self->sorted.assign(40, DAT_0039dc8c);
    for (int i = 0; i < 40; i++)
        { int key = FUN_00066038(&self->sort, i + 1, 0); self->sorted[i] = key; }
    Sort(self->sorted.begin(), self->sorted.end());
    FUN_0024c1d8(self->window);
    if (self->online)
        FUN_001c1f44(DAT_003eaad8, 6);
    self->state = 1;
    FUN_00000028();
    return 1;
}
