/* HSTMATCH module=EBOOT.BIN start=0x00204ac8 end=0x00204c80 symbol=__dt__18SlotOwner_00204ac8Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): written as the destructor of a class with a vector member; exact match verified; names and types await human review. */
#pragma inline_depth(8)

/* Window of a slot; f50 is set while it is still in use. */
struct SlotWindow {
    virtual ~SlotWindow();
    char pad04[0x50 - 4];
    int f50;                /* 0x50 */
};

extern "C" {
extern SlotWindow *DAT_0034b340[];
void FUN_00091c48(SlotWindow *window, int mode);
void FUN_00092ff8(SlotWindow *window);
}

/* The vector of the library: a base with its own destructor inside two class levels. */
struct C_000b42f8 { int w[3]; ~C_000b42f8(); };
struct ItemStorage : C_000b42f8 {};
struct ItemList { ItemStorage items; };

struct SlotOwner_00204ac8;
extern "C" void FUN_00205428(SlotOwner_00204ac8 *self);

struct SlotOwner_00204ac8 {
    int unk00;
    int idx;                /* 0x04 */
    unsigned char b8;       /* 0x08 */
    unsigned char b9;       /* 0x09 */
    char pad0a[2];
    ItemList items;         /* 0x0c */

    void DeleteWindow()
    {
        if (DAT_0034b340[idx] != 0) {
            delete DAT_0034b340[idx];
            DAT_0034b340[idx] = 0;
        }
    }
    ~SlotOwner_00204ac8();
};

SlotOwner_00204ac8::~SlotOwner_00204ac8()
{
    if (b8 != 0) {
        if (b9 != 0) {
            DeleteWindow();
        } else if (DAT_0034b340[idx] != 0) {
            if (DAT_0034b340[idx]->f50 != 0) {
                FUN_00091c48(DAT_0034b340[idx], 0);
                FUN_00092ff8(DAT_0034b340[idx]);
            } else {
                DeleteWindow();
            }
        }
    } else {
        DeleteWindow();
    }
    FUN_00205428(this);
}
