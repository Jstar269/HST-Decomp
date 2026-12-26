/* HSTMATCH module=EBOOT.BIN start=0x001ff69c end=0x001ffcc0 symbol=__ct__10C_001ff69cFv lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
extern "C" void FUN_002175a4(void *);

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
    AnimPart() { FUN_002175a4(this); }
};

struct C_001ff69c {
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
    C_001ff69c();
};

C_001ff69c::C_001ff69c()
{
    layout = 0;
    unk70c = 0;
    unk710 = 0;
}
