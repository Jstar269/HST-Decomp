/* HSTMATCH module=hstp_trans_main.prx start=0x0028f0bc end=0x0028f3ac symbol=FUN_0028f0bc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
enum { ROWS = 5, COLUMNS = 20, EXTRAS = 4 };

struct Tag {};
struct Extras { unsigned char b0, b1, b2, b3; };
struct Pattern {
    signed char cell[ROWS][COLUMNS];
    Extras extra;           /* 0x64 */
    Pattern() {}
};
struct PatternVec;
struct Tree;
struct CsvReaderBase;
struct CsvReader;
extern "C" {
extern const char DAT_003a7504[];
extern const char DAT_003a7530[];
extern const char DAT_003a7570[];
extern const char DAT_003a7560[];
void FUN_0028f3ac(const char *, ...);
extern char DAT_003a7500[];
extern char DAT_003b0388[];
void *FUN_000114c0(void *dst, int value, unsigned size);
void FUN_00065884(CsvReaderBase *reader);
void FUN_000658cc(CsvReaderBase *reader, int flag);
int FUN_00065fa4(CsvReader *reader);
int FUN_00065fac(CsvReader *reader, int row);
signed char FUN_00066038(CsvReader *reader, unsigned column, int row);
int FUN_00066260(CsvReader *reader, const char *path, int keys, int columns, const char *separator);
void FUN_0006778c(Tree *tree, int flag);
void FUN_0008c8b8(PatternVec *self, int count, Tag);
void FUN_0008d97c(Tree *tree);
void FUN_0028f3d8(PatternVec *self, const Pattern &x, Tag);
void FUN_0028f41c(PatternVec *self, unsigned count);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_0028f3ac(DAT_003a7504, txt, DAT_003a7560, line); for (;;) {} } } while (0)

struct Tree {
    int word[4];
    Tree() { FUN_0008d97c(this); }
    ~Tree() { FUN_0006778c(this, 0); }
};
struct CsvReaderBase {
    const void *vtable;
    int rows[3];
    CsvReaderBase()
    {
        FUN_00065884(this);
        vtable = DAT_003b0388;
    }
    ~CsvReaderBase() { FUN_000658cc(this, 0); }
};
struct CsvReader : CsvReaderBase {
    Tree byKey;             /* 0x10 */
    Tree byColumn;          /* 0x20 */
    ~CsvReader() { vtable = DAT_003b0388; }
};
inline void *operator new(unsigned, void *p) { return p; }

struct PatternVec {
    Pattern *data;
    unsigned size;
    unsigned cap;
    void clear() { Shrink(size, Tag()); }
    void Shrink(int n, Tag) { FUN_0008c8b8(this, n, Tag()); }
    void reserve(unsigned n)
    {
        if (cap < n)
            FUN_0028f41c(this, n);
    }
    void push_back(const Pattern &x)
    {
        if (size < cap) {
            new (data + size) Pattern(x);
            size++;
        } else {
            FUN_0028f3d8(this, x, Tag());
        }
    }
};
extern "C" void FUN_0028f0bc(PatternVec *patterns, const char *path)
{
    patterns->clear();
    CsvReader reader;
    if (FUN_00066260(&reader, path, 0, 0, DAT_003a7500)) {
        int numRow = FUN_00065fa4(&reader);
        bool hasExtra;
        if (numRow == COLUMNS + EXTRAS) {
            hasExtra = true;
        } else {
            hasExtra = false;
            HST_ASSERT(numRow == COLUMNS, DAT_003a7530, 29);
        }
        int count = FUN_00065fac(&reader, 0);
        HST_ASSERT(count % ROWS == 0, DAT_003a7570, 33);
        patterns->reserve(count / ROWS);
        for (int row = 0; row < count;) {
            Pattern pattern;
            FUN_000114c0(&pattern, 0, sizeof(pattern));
            for (int i = 0; i < ROWS; i++) {
                for (unsigned c = 0; c < COLUMNS; c++)
                    pattern.cell[i][c] = FUN_00066038(&reader, c, row);
                row++;
            }
            if (hasExtra) {
                for (unsigned c = 0; c < EXTRAS; c++)
                    (&pattern.extra.b0)[c] = FUN_00066038(&reader, c + COLUMNS, row - 1);
            }
            patterns->push_back(pattern);
        }
    }
}
