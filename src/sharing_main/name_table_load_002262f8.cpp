/* HSTMATCH module=hstp_trans_main.prx start=0x002262f8 end=0x002264bc symbol=FUN_002262f8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */

extern "C" {
extern const char DAT_00397e64[];
extern const char DAT_00397e90[];
extern const char DAT_00397eb0[];
extern const char DAT_00397ea0[];
void FUN_002264bc(const char *, ...);
extern char DAT_003b0388[];
extern char DAT_00397e60[];
void FUN_00065884(void *);
void FUN_000658cc(void *, int);
void FUN_0008d97c(void *);
void FUN_0006778c(void *, int);
int FUN_00066260(void *, const char *, int, int, char *);
int FUN_00065fa4(void *);
const char *FUN_000661a8(void *, int, int);
int FUN_00066038(void *, int, int);
char *FUN_000149a8(char *, const char *);
void *FUN_00000a90(int);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_002264bc(DAT_00397e64, txt, DAT_00397ea0, line); for (;;) {} } } while (0)

struct Tree {
    int w[4];
    Tree() { FUN_0008d97c(this); }
    ~Tree() { FUN_0006778c(this, 0); }
};

struct CsvBase {
    const void *vtbl;
    int rows[3];
    CsvBase()
    {
        FUN_00065884(this);
        vtbl = DAT_003b0388;
    }
    ~CsvBase() { FUN_000658cc(this, 0); }
};

struct CsvTable : CsvBase {
    Tree by_key;
    Tree by_column;
    ~CsvTable() { vtbl = DAT_003b0388; }
};

struct NameEntry {
    char kind;
    char name[32];
};

struct NameTable {
    NameEntry *entries;
};

extern "C" int FUN_002262f8(NameTable *self, const char *path, int unitNum)
{
    int loaded = 0;
    CsvTable csv;
    if (FUN_00066260(&csv, path, 0, 0, DAT_00397e60) != 0) {
        HST_ASSERT(!self->entries, DAT_00397e90, 294);
        HST_ASSERT(FUN_00065fa4(&csv) == unitNum, DAT_00397eb0, 295);
        self->entries = (NameEntry *)FUN_00000a90(FUN_00065fa4(&csv) * sizeof(NameEntry));
        for (int row = 0; row < FUN_00065fa4(&csv); row++) {
            self->entries[row].kind = FUN_00066038(&csv, row, 0);
            FUN_000149a8(self->entries[row].name, FUN_000661a8(&csv, row, 1));
        }
        loaded = 1;
    }
    return loaded;
}
