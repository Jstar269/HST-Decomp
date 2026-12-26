/* HSTMATCH module=hstp_trans_main.prx start=0x0024b950 end=0x0024c0ec symbol=__ct__10C_0024b950Fv lang=c++ */
/* Reconstruction by an AI agent: port of option_screen_ctor_0023b7b8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
extern "C" {
extern const char DAT_003b2b98[];       /* vtable */
void *FUN_00000bcc(unsigned size);
void *FUN_000518d4(void *);
void *FUN_0010873c(void *);
void *FUN_002264e8(void *);
}

struct PaneRef {
    void *pane;
    PaneRef() : pane(0) {}
};

struct UnitCell {
    int v0, v1, v2, v3, v4;
    UnitCell() : v0(0), v1(0), v2(0), v3(0), v4(0) {}
};

struct LabelCell {
    int v0, v1, v2;
    LabelCell() : v0(0), v1(0), v2(0) {}
};

/* Every pane table is an array of a small class whose inline constructor clears it. */
struct C_0024b950 {
    const void *vtable;
    void *layout;                       /* 0x0004 */
    PaneRef panes[9];                   /* 0x0008 */
    UnitCell units[203];                /* 0x002c */
    LabelCell labels[14];               /* 0x1008 */
    LabelCell values[21];               /* 0x10b0 */
    LabelCell title[1];                 /* 0x11ac */
    char pad11b8[0x14c0 - 0x11b8];
    void *counter;                      /* 0x14c0 */
    char pad14c4[0x1748 - 0x14c4];
    void *unk1748;                      /* 0x1748 */
    int unk174c;
    int unk1750;                        /* 0x1750 */
    C_0024b950();
};

C_0024b950::C_0024b950() : vtable(DAT_003b2b98)
{
    void *mem = FUN_00000bcc(84);
    if (mem != 0)
        mem = FUN_0010873c(mem);
    layout = mem;
    unk1750 = 0;
    mem = FUN_00000bcc(72);
    if (mem != 0)
        mem = FUN_000518d4(mem);
    unk1748 = mem;
    mem = FUN_00000bcc(52);
    if (mem != 0)
        mem = FUN_002264e8(mem);
    counter = mem;
}
