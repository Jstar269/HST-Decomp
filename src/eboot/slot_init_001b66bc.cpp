/* HSTMATCH module=EBOOT.BIN start=0x001b66bc end=0x001b6868 symbol=FUN_001b66bc lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a3, via the km4 near miss) corrected by an AI agent: the 4/5/6/7 selector is a nested if on bytes 0x90/0x93/0x94 (else 0x91), each arm storing its own result; the final test takes the inverse of byte 0x45; corrected by an AI agent (Claude Code, claude-opus-5-6): typed object with its eighteen cells, as in src/sharing_main/state_reset_001c437c.cpp; exact match verified; names and types await human review. */
struct Cell {
    short a;
    short b;
    short c;
};

struct Global1e84 {
    char pad0[0x45];
    unsigned char b45;
};

extern "C" {
extern char DAT_0034179c;
extern unsigned char DAT_003386b8;
extern Global1e84 *DAT_00338b44;
int FUN_001b2af0(void *p, int mode);
void FUN_001b3e2c(void *p);
void FUN_001b41c8(void *p);
void FUN_001b4530(void *p);
void FUN_000622d4(int a, int b, int c, int d);
}

struct Obj {
    char pad0[0x4c];
    int i4c;
    int i50;
    int i54;
    int i58;
    char pad1[0x78 - 0x5c];
    unsigned char b78;
    unsigned char b79;
    char pad7a[2];
    int i7c;
    int i80;
    int i84;
    int i88;
    char pad2[0x90 - 0x8c];
    unsigned char b90;
    unsigned char b91;
    unsigned char b92;
    unsigned char b93;
    unsigned char b94;
    char pad95[0xa0 - 0x95];
    Cell *cells[18];
};

extern "C" void FUN_001b66bc(Obj *o)
{
    if (o->b90 != 0) {
        if (o->b93 != 0)
            o->i4c = FUN_001b2af0(&DAT_0034179c, 6);
        else if (o->b94 != 0)
            o->i4c = FUN_001b2af0(&DAT_0034179c, 5);
        else
            o->i4c = FUN_001b2af0(&DAT_0034179c, 4);
    } else if (o->b91 != 0) {
        o->i4c = FUN_001b2af0(&DAT_0034179c, 7);
    } else {
        o->i4c = FUN_001b2af0(&DAT_0034179c, 4);
    }
    FUN_001b3e2c(&DAT_0034179c);
    FUN_001b41c8(&DAT_0034179c);
    FUN_000622d4(3, 0x80, 0x80, 0);
    o->b78 = 1;
    o->b79 = 1;
    o->i7c = 0;
    o->i84 = 0;
    o->i88 = 0;
    o->i58 = 0;
    if (!(DAT_003386b8 != 0 && (DAT_00338b44->b45 != 0) ^ 1))
        FUN_001b4530(&DAT_0034179c);
    for (int i = 0; i < 18; i++) {
        Cell *c = o->cells[i];
        c->a = 0;
        c->b = 2;
        c->c = 0;
    }
}
