/* HSTMATCH module=EBOOT.BIN start=0x0027e7d0 end=0x0027ed88 symbol=FUN_0027e7d0 lang=c++ data=0x002fe798 */
/* Reconstruction by an AI agent from the disassembly (CSV reader recipe of item_tables_load_0028af58.cpp); exact match verified; names and types await human review. */
struct Tag {};

enum { COURT_COUNT = 21, COURT_LEVELS = 10, COURT_GIMMICKS = 9, COURT_ORDER_MAX = 1024, NOT_LISTED = 0x7fff };

extern "C" {
extern char DAT_003070bc[];
extern char DAT_00309c88[];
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
        vtbl = DAT_00309c88;
        FUN_000114c0(this, 0, sizeof(*this));
        get = -1;
        id = -1;
    }
    ~CourtRecord() { vtbl = DAT_00309c88; }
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
void FUN_000649c0(void *);
void FUN_00064a08(void *, int);
void FUN_0008c230(void *);
void FUN_00066338(void *, int);
int FUN_000651b8(void *, const char *, int, int, const char *);
int FUN_000650e0(void *);
int FUN_00065104(void *, int, int);
int FUN_00065364(void *, const char *);
const char *FUN_0006569c(void *, int, const char *);
unsigned FUN_00014a40(const char *);    /* strlen */
int FUN_0000d62c(const char *);         /* atoi */
void FUN_0001cfa4(Pair *, int, int);
void FUN_001a5bcc(RowVec<int> *, unsigned, const int &, Tag);
void FUN_0027ed88(const char *, ...);
void FUN_0027ee6c(RowVec<CourtRecord> *, unsigned, Tag);
void FUN_0027eedc(RowVec<CourtRecord> *, unsigned, const CourtRecord &, Tag);
void FUN_0027f04c(RowVec<CourtRecord> *, unsigned, const CourtRecord &, Tag);
}

struct Str {
    int w[4];
    Str() { FUN_0008c230(this); }
    ~Str() { FUN_00066338(this, 0); }
};

struct Base16 {
    int w[4];
    Base16()
    {
        FUN_000649c0(this);
        *(char **)this = DAT_003070bc;
    }
    ~Base16() { FUN_00064a08(this, 0); }
};

struct CsvTable : Base16 {
    Str a;
    Str b;
    ~CsvTable() { *(char **)this = DAT_003070bc; }
};

/* Integer of a cell, 0 when the column does not exist; `offset` counts on from the named column. */
static inline int Cell(CsvTable *csv, int row, const char *column)
{
    int value = 0;
    int i = FUN_00065364(csv, column);
    if (i >= 0)
        value = FUN_00065104(csv, row, i);
    return value;
}
static inline int Cell(CsvTable *csv, int row, const char *column, int offset)
{
    int value = 0;
    int i = FUN_00065364(csv, column);
    if (i >= 0)
        value = FUN_00065104(csv, row, i + offset);
    return value;
}
static inline void Resize(RowVec<CourtRecord> &v, unsigned n, const CourtRecord &x)
{
    if (n > v.size)
        FUN_0027eedc(&v, n - v.size, x, Tag());
    else if (n < v.size)
        FUN_0027ee6c(&v, v.size - n, Tag());
}

/* Loads the court table and lists the ids of the courts that can be won by their number. */
extern "C" void FUN_0027e7d0(CourtDatabase *self)
{
    CsvTable csv;
    if (FUN_000651b8(&csv, "data/common/court/Court_Court.txt", 0, 1, "\t") != 0) {
        int row = 1;
        int count = FUN_000650e0(&csv) - 1;
        int last = 0;
        CourtRecord blank;
        FUN_0027f04c(&self->courts, COURT_COUNT, blank, Tag());
        for (int n = 0; n < count; n++, row++) {
            const char *label = FUN_0006569c(&csv, row, "Label");
            int id = FUN_0000d62c(label + (FUN_00014a40(label) - 3));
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
        FUN_0001cfa4(order, 0, self->courts.Count() - 1);
        FUN_001a5bcc(&self->order, listed, -1, Tag());
        for (int i = 0; i < self->order.size; i++)
            self->order[i] = self->courts[order[i].index].id;
        FUN_0027ed88("--- CourtDatabase ---\n");
        for (int i = 0; i < self->courts.size; i++)
            FUN_0027ed88("ID=%d: Get=%d, No=%d\n", i, self->courts[i].get, self->courts[i].number);
        for (int i = 0; i < self->order.size; i++)
            FUN_0027ed88("No=%d: ID=%d\n", i, self->order[i]);
    }
}
