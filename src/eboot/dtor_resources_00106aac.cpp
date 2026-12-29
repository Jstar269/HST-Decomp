/* HSTMATCH module=EBOOT.BIN start=0x00106aac end=0x00106bb4 symbol=__dt__15Sprite_00307b38Fv lang=c++ */
/* Clone of src/sharing_main/dtor_resources_0010c634.cpp (hstclone.py tag u5fr2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the destructor as C++, each base class with its own; exact match verified; names and types await human review. */
/* The sprite of a sprite set, one class for each table of virtual functions that its constructor and this destructor
   store (sprite_create_pairs_00101220.cpp has the constructor). The names are the addresses of the tables. */
extern "C" {
extern const char DAT_00307b38[], DAT_00307b58[], DAT_00307bac[];
void FUN_000104e0(void *);          /* free */
}

struct SpriteSet;

struct B_00050fc0 {
    const void *vtable;
    char pad04[0x48 - 4];
    ~B_00050fc0();
};

struct Sprite_00307b58 : B_00050fc0 {
    SpriteSet *owner;               /* 0x48 */
    int index;                      /* 0x4c */
    ~Sprite_00307b58() { vtable = DAT_00307b58; }
};

struct Sprite_00307bac : Sprite_00307b58 {
    void *buffer;                   /* 0x50 */
    ~Sprite_00307bac()
    {
        vtable = DAT_00307bac;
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

struct Sprite_00307b38 : Sprite_00307bac {
    SpriteArrays *arrays;           /* 0x54 */
    bool ownsArrays;                /* 0x58 */
    ~Sprite_00307b38();
};

Sprite_00307b38::~Sprite_00307b38()
{
    vtable = DAT_00307b38;
    if (ownsArrays) {
        if (arrays != 0) {
            delete arrays;
            arrays = 0;
        }
    }
}
