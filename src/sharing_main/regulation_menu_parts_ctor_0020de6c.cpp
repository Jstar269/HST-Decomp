/* HSTMATCH module=hstp_trans_main.prx start=0x0020de6c end=0x0020e490 symbol=__ct__10C_0020de6cFv lang=c++ */
/* Reconstruction by an AI agent: port of regulation_menu_parts_ctor_001ff69c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
extern "C" void FUN_0022664c(void *);

/* The parts of a RegulationMenu (hst/regulation_menu.h) as its constructor sees them: every pane table is an array of a
   small class whose inline constructor clears it. */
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

struct AnimPart {
    char pad00[0x8c];
    AnimPart() { FUN_0022664c(this); }
};

struct C_0020de6c {
    int unk000;
    void *layout;                       /* 0x004 */
    PaneRef panes[10];                  /* 0x008 */
    UnitCell units[78];                 /* 0x030 */
    LabelCell labels[13];               /* 0x648 */
    LabelCell extra[3];                 /* 0x6e4 */
    int unk708;
    int unk70c;                         /* 0x70c */
    int unk710;                         /* 0x710 */
    int unk714;
    AnimPart anim0, anim1, anim2, anim3, anim4, anim5, anim6, anim7, anim8;     /* 0x718 */
    C_0020de6c();
};

C_0020de6c::C_0020de6c()
{
    layout = 0;
    unk70c = 0;
    unk710 = 0;
}
