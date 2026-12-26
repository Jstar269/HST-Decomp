/* HSTMATCH module=EBOOT.BIN start=0x002392dc end=0x002395f8 symbol=FUN_002392dc lang=c++ */
/* Clone of src/sharing_main/status_init_00249474.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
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
extern const char DAT_002f531c[];     /* "Status" */
extern const char DAT_002f5324[];     /* "menu/status_01.xb" */
extern const char DAT_002f5338[];     /* "data/menu/status/status_param.csv" */
extern const char DAT_002f535c[];     /* "data/menu/status/status_param_color.csv" */
extern const char DAT_002f5384[];     /* "data/menu/status/status_param_scroll.csv" */
extern const char DAT_002f53b4[];     /* "data/menu/status/sort.csv" */
extern const char DAT_002f53b0[];     /* "," */
extern const int DAT_002f5314;
extern const int DAT_002f5318;
extern char DAT_0030ebf4[];
extern char DAT_0034179c[];
extern SaveData *DAT_00341ccc;
void FUN_00000020(const char *);
void FUN_00000028(void);
void FUN_0001ca58(void *, const char *);
void FUN_0001cb88(void *);
void FUN_0017ae48(void *, void *, const char *, int);
void FUN_0017b260(void *, void *, const char *, int);
void FUN_000651b8(Csv *, const char *, int, int, const char *);
int FUN_00065104(Csv *, int, int);
void FUN_001b3378(void *, int);
void FUN_001b3ce8(void *, int);
void *FUN_000114c0(void *, int, unsigned);
Character *FUN_00193474(int);
int FUN_002acd28(int);
void FUN_0023b020(RowVector *, unsigned, const Row &, Tag);
void FUN_00054510(IntVector *, const int &, Tag);
void FUN_001a5bcc(IntVector *, unsigned, const int &, Tag);
void FUN_0023c040(void *);
void FUN_0023a928(int *, int *, Tag);
}

struct RowVector {
    Row *data;
    unsigned size;
    unsigned capacity;
    Row &operator[](unsigned i) { return data[i]; }
    void assign(unsigned n, const Row &x) { Fill(n, x, Tag()); }
    void Fill(unsigned n, const Row &x, Tag) { FUN_0023b020(this, n, x, Tag()); }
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
    void Fill(unsigned n, const int &x, Tag) { FUN_001a5bcc(this, n, x, Tag()); }
    void push_back(const int &x)
    {
        if (size < capacity) {
            ++size;
            back() = x;
        } else {
            FUN_00054510(this, x, Tag());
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

static inline void Sort(int *first, int *last, Tag tag = Tag()) { FUN_0023a928(first, last, Tag()); }

extern "C" int FUN_002392dc(Status *self)
{
    FUN_00000020(DAT_002f531c);
    FUN_0001ca58(DAT_0030ebf4, DAT_002f5324);
    FUN_0017ae48(&self->paramCount, self->params, DAT_002f5338, 4);
    FUN_0017b260(self->colorCounts, self->colors, DAT_002f535c, 24);
    FUN_000651b8(&self->scroll, DAT_002f5384, 1, 0, DAT_002f53b0);
    FUN_000651b8(&self->sort, DAT_002f53b4, 0, 0, DAT_002f53b0);
    if (self->online)
        FUN_001b3378(DAT_0034179c, 6);
    FUN_0001cb88(DAT_0030ebf4);
    Row empty;
    FUN_000114c0(&empty, 0, sizeof(empty));
    self->rows.assign(15, empty);
    int n = 0;
    for (int i = 0; i < 15; i++) {
        Character *character = FUN_00193474(i);
        CharacterRecord *record = DAT_00341ccc->Record(i);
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
        if (FUN_002acd28(i))
            self->items.push_back(i);
    }
    self->keys.assign(40, DAT_002f5314);
    for (int i = 0; i < 40; i++)
        { int key = FUN_00065104(&self->sort, i + 1, 0); self->keys[i] = key; }
    self->sorted.assign(40, DAT_002f5318);
    for (int i = 0; i < 40; i++)
        { int key = FUN_00065104(&self->sort, i + 1, 0); self->sorted[i] = key; }
    Sort(self->sorted.begin(), self->sorted.end());
    FUN_0023c040(self->window);
    if (self->online)
        FUN_001b3ce8(DAT_0034179c, 6);
    self->state = 1;
    FUN_00000028();
    return 1;
}
