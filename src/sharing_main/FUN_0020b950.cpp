/* HSTMATCH module=hstp_trans_main.prx start=0x0020b950 end=0x0020bab0 symbol=__ct__18GameState_0020b950Fi lang=c++ */
/* Clone of src/eboot/FUN_001fd180.cpp (hstclone.py tag dsn45): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a2/v0c) corrected by an AI agent (Claude Code, claude-opus-5-6): written as the constructor of a class with a base and its members; exact match verified; names and types await human review. */
#include "hst/types.h"

enum { MODEL_COUNT = 2, CLEARED_COUNT = 21 };

extern "C" {
void *FUN_000114c0(void *dst, int value, unsigned int size);
void FUN_0020de6c(void *part);
void FUN_002101cc(void *part);
}

struct B_0001ec44 {
    virtual ~B_0001ec44();
    char pad04[0x3c - 4];
    B_0001ec44();
};

struct Settings {
    char pad00[0x24];
    short unk24;
    char pad26[0x68 - 0x26];
    short unk68;
    short unk6a;
    Settings()
    {
        FUN_000114c0(this, 0, sizeof(Settings));
        unk68 = -1;
        unk6a = -1;
        unk24 = -1;
    }
};

struct PartC8 {
    char data[0xcd0 - 0xc8];
    PartC8() { FUN_0020de6c(this); }
};

struct C_0005c2f8 { char data[0x2c0]; C_0005c2f8(); ~C_0005c2f8(); };

struct Part1250 {
    char data[0x40];
    Part1250() { FUN_002101cc(this); }
};

struct C_00065884 {
    virtual ~C_00065884();
    int rows[3];
    C_00065884();
};

struct C_0008d97c { int w[4]; C_0008d97c(); };

struct Csv_003b0388 : C_00065884 {
    C_0008d97c byKey;       /* 0x10 */
    C_0008d97c byColumn;    /* 0x20 */
    Csv_003b0388() {}
    virtual ~Csv_003b0388();
};

struct Counters {
    int count[CLEARED_COUNT];
    Counters()
    {
        int *p = count;
        for (int i = 0; i < CLEARED_COUNT; i++)
            *p++ = 0;
    }
};

struct GameState_0020b950 : B_0001ec44 {
    int unk3c;
    int unk40;
    int unk44;
    char pad48[4];
    int unk4c;
    int unk50;
    int unk54;
    Settings settings;      /* 0x58 */
    unsigned char unkc4;
    char padc5[3];
    PartC8 unkc8;
    C_0005c2f8 models[MODEL_COUNT]; /* 0xcd0 */
    Part1250 unk1250;
    unsigned char unk1290;
    unsigned char unk1291;
    unsigned char unk1292;
    char pad1293;
    Csv_003b0388 tableA;            /* 0x1294 */
    Csv_003b0388 tableB;            /* 0x12c4 */
    Counters counters;      /* 0x12f4 */
    GameState_0020b950(int parent);
    virtual ~GameState_0020b950();
};

/* The state in use. */
extern "C" {
extern GameState_0020b950 *DAT_003f3474;
void FUN_0001ef34(int parent, GameState_0020b950 *self);
}

GameState_0020b950::GameState_0020b950(int parent)
{
    DAT_003f3474 = this;
    unk3c = 0;
    unk40 = 0;
    unk44 = 0;
    unkc4 = 0;
    unk4c = 1;
    unk50 = 0;
    unk54 = 0;
    FUN_0001ef34(parent, this);
    unk1290 = 0;
    unk1291 = 0;
    unk1292 = 1;
}
