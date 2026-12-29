/* HSTMATCH module=EBOOT.BIN start=0x001fd180 end=0x001fd2e0 symbol=__ct__18GameState_001fd180Fi lang=c++ */
/* Ghidra pseudocode (hstgen.py tag gen-a2/v0c) corrected by an AI agent (Claude Code, claude-opus-5-6): written as the constructor of a class with a base and its members; exact match verified; names and types await human review. */
#include "hst/types.h"

enum { MODEL_COUNT = 2, CLEARED_COUNT = 21 };

extern "C" {
void *FUN_000114c0(void *dst, int value, unsigned int size);
void FUN_001ff69c(void *part);
void FUN_002019fc(void *part);
}

struct B_0001f06c {
    virtual ~B_0001f06c();
    char pad04[0x3c - 4];
    B_0001f06c();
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
    PartC8() { FUN_001ff69c(this); }
};

struct C_0005b670 { char data[0x2c0]; C_0005b670(); ~C_0005b670(); };

struct Part1250 {
    char data[0x40];
    Part1250() { FUN_002019fc(this); }
};

struct C_000649c0 {
    virtual ~C_000649c0();
    int rows[3];
    C_000649c0();
};

struct C_0008c230 { int w[4]; C_0008c230(); };

struct Csv_003070bc : C_000649c0 {
    C_0008c230 byKey;       /* 0x10 */
    C_0008c230 byColumn;    /* 0x20 */
    Csv_003070bc() {}
    virtual ~Csv_003070bc();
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

struct GameState_001fd180 : B_0001f06c {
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
    C_0005b670 models[MODEL_COUNT]; /* 0xcd0 */
    Part1250 unk1250;
    unsigned char unk1290;
    unsigned char unk1291;
    unsigned char unk1292;
    char pad1293;
    Csv_003070bc tableA;            /* 0x1294 */
    Csv_003070bc tableB;            /* 0x12c4 */
    Counters counters;      /* 0x12f4 */
    GameState_001fd180(int parent);
    virtual ~GameState_001fd180();
};

/* The state in use. */
extern "C" {
extern GameState_001fd180 *DAT_0034a13c;
void FUN_0001f21c(int parent, GameState_001fd180 *self);
}

GameState_001fd180::GameState_001fd180(int parent)
{
    DAT_0034a13c = this;
    unk3c = 0;
    unk40 = 0;
    unk44 = 0;
    unkc4 = 0;
    unk4c = 1;
    unk50 = 0;
    unk54 = 0;
    FUN_0001f21c(parent, this);
    unk1290 = 0;
    unk1291 = 0;
    unk1292 = 1;
}
