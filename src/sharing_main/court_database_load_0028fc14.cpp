/* HSTMATCH module=hstp_trans_main.prx start=0x0028fc14 end=0x002901fc symbol=FUN_0028fc14 lang=c++ data=0x003a759c */
/* Reconstruction by an AI agent: port of court_database_load_0027e7d0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct Tag {};

enum { COURT_COUNT = 21, COURT_LEVELS = 10, COURT_GIMMICKS = 9, COURT_ORDER_MAX = 1024, NOT_LISTED = 0x7fff };

extern "C" {
extern char DAT_003b0388[];
extern char DAT_003b2f70[];
void *FUN_000114c0(void *, int, int);
}

/* One court of the shop: when it is won, its price and its place in the list. */
struct CourtRecord { /* size 0x28 */
    const void *vtbl;           /* 0x00 */
    short get;                  /* 0x04 negative: not in the list */
    short price;                /* 0x06 */
    short number;               /* 0x08 */
    short surface;              /* 0x0a */
    short bound;                /* 0x0c */
    short fast;                 /* 0x0e */
    short gallery;              /* 0x10 */
    char level[COURT_LEVELS];   /* 0x12 */
    char gimmick[COURT_GIMMICKS]; /* 0x1c */
    char sharing;               /* 0x25 */
    short id;                   /* 0x26 */
    CourtRecord()
    {
        vtbl = DAT_003b2f70;
        FUN_000114c0(this, 0, sizeof(*this));
        get = -1;
        id = -1;
    }
    ~CourtRecord() { vtbl = DAT_003b2f70; }
};

template <class T> struct RowVec {
    T *data;
    unsigned size;
    unsigned cap;
    int Count() const { return size; }
    T &operator[](unsigned i) { return data[i]; }
};

struct Pair { int key; int index; };

struct CourtDatabase {
    int unk0;
    RowVec<CourtRecord> courts; /* 0x04 by id */
    RowVec<int> order;          /* 0x10 ids by number */
};

extern "C" {
void FUN_00065884(void *);
void FUN_000658cc(void *, int);
void FUN_0008d97c(void *);
void FUN_0006778c(void *, int);
int FUN_00066260(void *, const char *, int, int, const char *);
int FUN_00065fa4(void *);
int FUN_00066038(void *, int, int);
int FUN_00066400(void *, const char *);
const char *FUN_00066958(void *, int, const char *);
unsigned FUN_00014a40(const char *);    /* strlen */
int FUN_0000d644(const char *);         /* atoi */
void FUN_0001cbf0(Pair *, int, int);
void FUN_001b3198(RowVec<int> *, unsigned, const int &, Tag);
void FUN_002901fc(const char *, ...);
void FUN_002902e0(RowVec<CourtRecord> *, unsigned, Tag);
void FUN_00290350(RowVec<CourtRecord> *, unsigned, const CourtRecord &, Tag);
void FUN_002904c0(RowVec<CourtRecord> *, unsigned, const CourtRecord &, Tag);
}

struct Str {
    int w[4];
    Str() { FUN_0008d97c(this); }
    ~Str() { FUN_0006778c(this, 0); }
};

struct Base16 {
    int w[4];
    Base16()
    {
        FUN_00065884(this);
        *(char **)this = DAT_003b0388;
    }
    ~Base16() { FUN_000658cc(this, 0); }
};

struct CsvTable : Base16 {
    Str a;
    Str b;
    ~CsvTable() { *(char **)this = DAT_003b0388; }
};

/* Integer of a cell, 0 when the column does not exist; `offset` counts on from the named column. */
static inline int Cell(CsvTable *csv, int row, const char *column)
{
    int value = 0;
    int i = FUN_00066400(csv, column);
    if (i >= 0)
        value = FUN_00066038(csv, row, i);
    return value;
}
static inline int Cell(CsvTable *csv, int row, const char *column, int offset)
{
    int value = 0;
    int i = FUN_00066400(csv, column);
    if (i >= 0)
        value = FUN_00066038(csv, row, i + offset);
    return value;
}
static inline void Resize(RowVec<CourtRecord> &v, unsigned n, const CourtRecord &x)
{
    if (n > v.size)
        FUN_00290350(&v, n - v.size, x, Tag());
    else if (n < v.size)
        FUN_002902e0(&v, v.size - n, Tag());
}

#define COURT_ASSERT(c, text, line) \
    if (!(c)) { \
        FUN_002901fc("assertion \"%s\" failed: file \"%s\", line %d\n", text, "court_database.cpp", line); \
        for (;;) {} \
    }

/* Loads the court table and lists the ids of the courts that can be won by their number. */
extern "C" void FUN_0028fc14(CourtDatabase *self)
{
    CsvTable csv;
    if (FUN_00066260(&csv, "data/common/court/Court_Court.txt", 0, 1, "\t") != 0) {
        int row = 1;
        int count = FUN_00065fa4(&csv) - 1;
        int last = 0;
        CourtRecord blank;
        FUN_002904c0(&self->courts, COURT_COUNT, blank, Tag());
        for (int n = 0; n < count; n++, row++) {
            const char *label = FUN_00066958(&csv, row, "Label");
            int id = FUN_0000d644(label + (FUN_00014a40(label) - 3));
            CourtRecord &r = self->courts[id];
            r.get = Cell(&csv, row, "Get");
            r.price = Cell(&csv, row, "Price");
            r.number = Cell(&csv, row, "No");
            r.surface = Cell(&csv, row, "Sf");
            r.bound = Cell(&csv, row, "Bound");
            r.fast = Cell(&csv, row, "Fast");
            r.gallery = Cell(&csv, row, "Gallery");
            for (int i = 0; i < COURT_LEVELS; i++)
                r.level[i] = Cell(&csv, row, "L1", i);
            for (int i = 0; i < COURT_GIMMICKS; i++)
                r.gimmick[i] = Cell(&csv, row, "Gim1", i);
            r.sharing = Cell(&csv, row, "Sharing");
            r.id = id;
            if (last < id)
                last = id;
        }
        COURT_ASSERT(last < COURT_COUNT, "labelNoMax < eMT_COURT_NUM", 115);
        Resize(self->courts, last + 1, blank);
        Pair order[COURT_ORDER_MAX];
        order[0].key = 0;
        order[0].index = 0;
        Pair *entry = order;
        int listed = 0;
        for (int i = 0; i < self->courts.size; i++) {
            if (self->courts[i].get >= 0) {
                listed++;
                entry[i].key = self->courts[i].number;
                entry[i].index = i;
            } else {
                entry[i].key = NOT_LISTED;
                entry[i].index = i;
            }
        }
        FUN_0001cbf0(order, 0, self->courts.Count() - 1);
        FUN_001b3198(&self->order, listed, -1, Tag());
        for (int i = 0; i < self->order.size; i++)
            self->order[i] = self->courts[order[i].index].id;
        FUN_002901fc("--- CourtDatabase ---\n");
        for (int i = 0; i < self->courts.size; i++)
            FUN_002901fc("ID=%d: Get=%d, No=%d\n", i, self->courts[i].get, self->courts[i].number);
        for (int i = 0; i < self->order.size; i++)
            FUN_002901fc("No=%d: ID=%d\n", i, self->order[i]);
    }
}
