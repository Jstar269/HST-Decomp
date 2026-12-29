/* HSTMATCH module=EBOOT.BIN start=0x001eb784 end=0x001eb960 symbol=__ct__10C_001eb784Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor, whose `this` keeps the indexing; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"

struct PauseCursor {
    int unk00[6];
};

struct C_001eb784 : B_00102e38 {
    C_001eb784();
    virtual ~C_001eb784();

    Pane *layer[5];        /* 0x54 */
    Element *element[28];  /* 0x68 */
    Pane *button[2];       /* 0xd8 */
    int unke0;
    int unke4[2];          /* 0xe4 */
    PauseCursor cursor[2]; /* 0xec */
    int unk11c[2];
    int unk124[2];
    bool unk12c;
    bool unk12d;
    bool unk12e;
    bool unk12f;
    char pad130[4];
    int unk134;
    int unk138;
};

extern "C" {
extern char DAT_002ee3e0[]; /* "data/menu/inpane/inp_newpouse/inp_pouse.lay" */
extern float DAT_002ec1c4;
extern const char *DAT_002ee144[5];
extern ElementDef DAT_002ee288[28];
extern int DAT_002ee3d8[2];
void FUN_00104118(C_001eb784 *, const char *, int);
void FUN_00103540(float, C_001eb784 *);
Pane *FUN_001039d8(C_001eb784 *, const char *, int);
Element *FUN_001026b8(Pane *, const char *);
void FUN_000ffc3c(Element *, int);
}

/* Builds the pause pane: layers, named elements and the two buttons. */
C_001eb784::C_001eb784()
{
    FUN_00104118(this, DAT_002ee3e0, 0);
    FUN_00103540(DAT_002ec1c4, this);
    for (int i = 0; i < 5; i++) {
        (layer[i] = FUN_001039d8(this, DAT_002ee144[i], 0))->SetPriority(-2);
    }
    for (int i = 0; i < 28; i++) {
        Element *found = FUN_001026b8(layer[DAT_002ee288[i].layer], DAT_002ee288[i].name);
        element[i] = found;
        if (found != 0) {
            FUN_000ffc3c(found, -256);
            DAT_002ee288[i].frame = element[i]->frame;
        }
    }
    for (int i = 0; i < 2; i++) {
        button[i] = element[DAT_002ee3d8[i]]->pane;
        button[i]->SetPriority(-16);
    }
    unke0 = 1;
    for (int i = 0; i < 2; i++) {
        unke4[i] = 0;
        unk11c[i] = 0;
        unk124[i] = -1;
        cursor[i].unk00[0] = 0;
        cursor[i].unk00[1] = 0;
        cursor[i].unk00[2] = 0;
        cursor[i].unk00[3] = 0;
        cursor[i].unk00[4] = 0;
        cursor[i].unk00[5] = 0;
    }
    unk12c = false;
    unk12d = false;
    unk12e = false;
    unk12f = false;
    unk134 = 0;
    unk138 = 0;
}
