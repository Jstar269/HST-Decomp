/* HSTMATCH module=hstp_trans_main.prx start=0x0010c634 end=0x0010c73c symbol=__dt__15Sprite_003b0e04Fv lang=c++ */
/* Ghidra pseudocode (hstgen.py tag sh2, variant v0c) corrected by an AI agent; corrected by an AI agent (Claude Code, claude-opus-5-6): the destructor as C++, each base class with its own; exact match verified; names and types await human review. */
/* The sprite of a sprite set, one class for each table of virtual functions that its constructor and this destructor
   store (sprite_create_pairs_00106b90.cpp has the constructor). The names are the addresses of the tables. */
extern "C" {
extern const char DAT_003b0e04[], DAT_003b0e24[], DAT_003b0e78[];
void FUN_000104e0(void *);          /* free */
}

struct SpriteSet;

struct B_000518d4 {
    const void *vtable;
    char pad04[0x48 - 4];
    ~B_000518d4();
};

struct Sprite_003b0e24 : B_000518d4 {
    SpriteSet *owner;               /* 0x48 */
    int index;                      /* 0x4c */
    ~Sprite_003b0e24() { vtable = DAT_003b0e24; }
};

struct Sprite_003b0e78 : Sprite_003b0e24 {
    void *buffer;                   /* 0x50 */
    ~Sprite_003b0e78()
    {
        vtable = DAT_003b0e78;
        if (buffer != 0) {
            FUN_000104e0(buffer);
            buffer = 0;
        }
    }
};

/* Two arrays that belong to a sprite. */
struct SpriteArrays {
    int count;
    char *first;                    /* 0x04 */
    char *second;                   /* 0x08 */
    ~SpriteArrays()
    {
        if (second != 0) {
            delete[] second;
            second = 0;
        }
        if (first != 0) {
            delete[] first;
            first = 0;
        }
    }
};

struct Sprite_003b0e04 : Sprite_003b0e78 {
    SpriteArrays *arrays;           /* 0x54 */
    bool ownsArrays;                /* 0x58 */
    ~Sprite_003b0e04();
};

Sprite_003b0e04::~Sprite_003b0e04()
{
    vtable = DAT_003b0e04;
    if (ownsArrays) {
        if (arrays != 0) {
            delete arrays;
            arrays = 0;
        }
    }
}
