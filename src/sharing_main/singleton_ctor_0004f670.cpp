/* HSTMATCH module=hstp_trans_main.prx start=0x0004f670 end=0x0004f7ec symbol=__ct__10C_0004f670Fv lang=c++ data=0x00376530 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): written in C++ as a real constructor with plain arrays; exact match verified; names and types await human review. Data: its string literals (2 strings, 0x00376530-0x00376546) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

enum { ENTRY_COUNT = 576, NAME_SIZE = 6 };

/* A growing array of pointers, empty at first. It has two layers: the destructor of the object (0x0004f7ec) tests the
   address of this member once for each before it releases the storage (0x00050ed4). */
struct ArrayBase {
    void **data;
    unsigned size;
    unsigned capacity;
    ArrayBase() : data(0), size(0), capacity(0) {}
    ~ArrayBase();
};

struct Array : ArrayBase {
    Array() {}
    ~Array();
};

struct Entry {
    char *name;
    char pad04[0x10 - 4];
};

/* The object that owns the 576 named entries; there is only one. */
struct C_0004f670 {
    C_0004f670();

    char pad00000[0x1fc];
    bool unk1fc;                        /* 0x001fc */
    int unk200;
    Entry entries[ENTRY_COUNT];         /* 0x00204 */
    char pad02604[0x18e04 - 0x2604];
    char names[ENTRY_COUNT][NAME_SIZE]; /* 0x18e04 */
    char pad19b84[0x1a008 - 0x19b84];
    bool unk1a008;
    bool unk1a009;
    int unk1a00c;
    int unk1a010;
    int unk1a014;
    int unk1a018;
    int unk1a01c;
    char pad1a020[0x1a0a0 - 0x1a020];
    bool unk1a0a0;
    int unk1a0a4;
    Array models;                       /* 0x1a0a8 */
};

extern "C" {
extern bool DAT_003d4570;               /* the object exists */
void FUN_0004efe0(const char *, ...);
void FUN_000114c0(void *, int, int);    /* memset */
int FUN_000143b0(char *, const char *, ...);    /* sprintf */
void FUN_000514cc(C_0004f670 *, char, char, char, char);
}

/* Stops when the object exists already; otherwise clears the tables and names the entries ".0000", ".0001" ... */
C_0004f670::C_0004f670()
{
    if (DAT_003d4570) {
        FUN_0004efe0("already exist.\n");
        for (;;) {
        }
    }
    DAT_003d4570 = true;
    unk200 = 0;
    FUN_000114c0(entries, 0, 0x1a008 - 0x204);
    for (int i = 0; i < ENTRY_COUNT; i++) {
        FUN_000143b0(names[i], ".%04d", i);
        entries[i].name = names[i];
    }
    unk1a008 = true;
    unk1a009 = false;
    unk1a00c = 0;
    unk1a010 = 0;
    unk1a014 = 0;
    unk1a018 = 0;
    unk1a01c = 0;
    unk1a0a0 = true;
    unk1a0a4 = 0;
    unk1fc = true;
    FUN_000514cc(this, 0, 0, 0, 0);
}
