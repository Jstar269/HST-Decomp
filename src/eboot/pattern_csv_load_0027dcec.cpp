/* HSTMATCH module=EBOOT.BIN start=0x0027dcec end=0x0027df68 symbol=FUN_0027dcec lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Reads a CSV of 20-column cell patterns into a vector: every five rows are one pattern, and a file with 24 columns
   gives four more values from the last of the five rows. */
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
extern char DAT_002fe780[];
extern char DAT_003070bc[];
void *FUN_000114c0(void *dst, int value, unsigned size);
void FUN_000649c0(CsvReaderBase *reader);
void FUN_00064a08(CsvReaderBase *reader, int flag);
int FUN_000650e0(CsvReader *reader);
int FUN_000650e8(CsvReader *reader, int row);
signed char FUN_00065104(CsvReader *reader, unsigned column, int row);
int FUN_000651b8(CsvReader *reader, const char *path, int keys, int columns, const char *separator);
void FUN_00066338(Tree *tree, int flag);
void FUN_0008b1c8(PatternVec *self, int count, Tag);
void FUN_0008c230(Tree *tree);
void FUN_0027df68(PatternVec *self, const Pattern &x, Tag);
void FUN_0027dfac(PatternVec *self, unsigned count);
}
struct Tree {
    int word[4];
    Tree() { FUN_0008c230(this); }
    ~Tree() { FUN_00066338(this, 0); }
};
struct CsvReaderBase {
    const void *vtable;
    int rows[3];
    CsvReaderBase()
    {
        FUN_000649c0(this);
        vtable = DAT_003070bc;
    }
    ~CsvReaderBase() { FUN_00064a08(this, 0); }
};
struct CsvReader : CsvReaderBase {
    Tree byKey;             /* 0x10 */
    Tree byColumn;          /* 0x20 */
    ~CsvReader() { vtable = DAT_003070bc; }
};
inline void *operator new(unsigned, void *p) { return p; }

struct PatternVec {
    Pattern *data;
    unsigned size;
    unsigned cap;
    void clear() { Shrink(size, Tag()); }
    void Shrink(int n, Tag) { FUN_0008b1c8(this, n, Tag()); }
    void reserve(unsigned n)
    {
        if (cap < n)
            FUN_0027dfac(this, n);
    }
    void push_back(const Pattern &x)
    {
        if (size < cap) {
            new (data + size) Pattern(x);
            size++;
        } else {
            FUN_0027df68(this, x, Tag());
        }
    }
};
extern "C" void FUN_0027dcec(PatternVec *patterns, const char *path)
{
    patterns->clear();
    CsvReader reader;
    if (FUN_000651b8(&reader, path, 0, 0, DAT_002fe780)) {
        bool hasExtra = FUN_000650e0(&reader) == COLUMNS + EXTRAS;
        int count = FUN_000650e8(&reader, 0);
        patterns->reserve(count / ROWS);
        for (int row = 0; row < count;) {
            Pattern pattern;
            FUN_000114c0(&pattern, 0, sizeof(pattern));
            for (int i = 0; i < ROWS; i++) {
                for (unsigned c = 0; c < COLUMNS; c++)
                    pattern.cell[i][c] = FUN_00065104(&reader, c, row);
                row++;
            }
            if (hasExtra) {
                for (unsigned c = 0; c < EXTRAS; c++)
                    (&pattern.extra.b0)[c] = FUN_00065104(&reader, c + COLUMNS, row - 1);
            }
            patterns->push_back(pattern);
        }
    }
}
