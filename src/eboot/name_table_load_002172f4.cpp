/* HSTMATCH module=EBOOT.BIN start=0x002172f4 end=0x00217440 symbol=FUN_002172f4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

extern "C" {
extern char DAT_003070bc[];
extern char DAT_002efb1c[];
void FUN_000649c0(void *);
void FUN_00064a08(void *, int);
void FUN_0008c230(void *);
void FUN_00066338(void *, int);
int FUN_000651b8(void *, const char *, int, int, char *);
int FUN_000650e0(void *);
const char *FUN_0006517c(void *, int, int);
int FUN_00065104(void *, int, int);
char *FUN_000149a8(char *, const char *);
void *FUN_00000a90(int);
}

/* Lookup tree of the reader (4 words). */
struct Tree {
    int w[4];
    Tree() { FUN_0008c230(this); }
    ~Tree() { FUN_00066338(this, 0); }
};

struct CsvBase {
    const void *vtbl;
    int rows[3];
    CsvBase()
    {
        FUN_000649c0(this);
        vtbl = DAT_003070bc;
    }
    ~CsvBase() { FUN_00064a08(this, 0); }
};

/* CSV table reader. */
struct CsvTable : CsvBase {
    Tree by_key;
    Tree by_column;
    ~CsvTable() { vtbl = DAT_003070bc; }
};

/* One table entry: kind byte and name. */
struct NameEntry {
    char kind;
    char name[32];
};

struct NameTable {
    NameEntry *entries;
};

/* Loads the table from a CSV file; returns whether the file could be read. */
extern "C" int FUN_002172f4(NameTable *self, const char *path)
{
    int loaded = 0;
    CsvTable csv;
    if (FUN_000651b8(&csv, path, 0, 0, DAT_002efb1c) != 0) {
        self->entries = (NameEntry *)FUN_00000a90(FUN_000650e0(&csv) * sizeof(NameEntry));
        for (int row = 0; row < FUN_000650e0(&csv); row++) {
            self->entries[row].kind = FUN_00065104(&csv, row, 0);
            FUN_000149a8(self->entries[row].name, FUN_0006517c(&csv, row, 1));
        }
        loaded = 1;
    }
    return loaded;
}
