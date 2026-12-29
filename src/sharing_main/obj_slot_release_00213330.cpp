/* HSTMATCH module=hstp_trans_main.prx start=0x00213330 end=0x002134e8 symbol=__dt__18SlotOwner_00213330Fv lang=c++ */
/* Clone of src/eboot/obj_slot_release_00204ac8.cpp (hstclone.py tag c071107): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): written as the destructor of a class with a vector member; exact match verified; names and types await human review. */
#pragma inline_depth(8)

/* Window of a slot; f50 is set while it is still in use. */
struct SlotWindow {
    virtual ~SlotWindow();
    char pad04[0x50 - 4];
    int f50;                /* 0x50 */
};

extern "C" {
extern SlotWindow *DAT_003f468c[];
void FUN_000938e0(SlotWindow *window, int mode);
void FUN_00094e8c(SlotWindow *window);
}

/* The vector of the library: a base with its own destructor inside two class levels. */
struct C_000b75e8 { int w[3]; ~C_000b75e8(); };
struct ItemStorage : C_000b75e8 {};
struct ItemList { ItemStorage items; };

struct SlotOwner_00213330;
extern "C" void FUN_00213c90(SlotOwner_00213330 *self);

struct SlotOwner_00213330 {
    int unk00;
    int idx;                /* 0x04 */
    unsigned char b8;       /* 0x08 */
    unsigned char b9;       /* 0x09 */
    char pad0a[2];
    ItemList items;         /* 0x0c */

    void DeleteWindow()
    {
        if (DAT_003f468c[idx] != 0) {
            delete DAT_003f468c[idx];
            DAT_003f468c[idx] = 0;
        }
    }
    ~SlotOwner_00213330();
};

SlotOwner_00213330::~SlotOwner_00213330()
{
    if (b8 != 0) {
        if (b9 != 0) {
            DeleteWindow();
        } else if (DAT_003f468c[idx] != 0) {
            if (DAT_003f468c[idx]->f50 != 0) {
                FUN_000938e0(DAT_003f468c[idx], 0);
                FUN_00094e8c(DAT_003f468c[idx]);
            } else {
                DeleteWindow();
            }
        }
    } else {
        DeleteWindow();
    }
    FUN_00213c90(this);
}
