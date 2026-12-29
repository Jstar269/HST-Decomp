/* HSTMATCH module=hstp_trans_main.prx start=0x001f9a60 end=0x001f9c3c symbol=__ct__10C_001f9a60Fv lang=c++ */
/* Clone of src/eboot/pause_pane_ctor_001eb784.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor, whose `this` keeps the indexing; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"

struct PauseCursor {
    int unk00[6];
};

struct C_001f9a60 : B_00102e38 {
    C_001f9a60();
    virtual ~C_001f9a60();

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
extern char DAT_0039630c[]; /* "data/menu/inpane/inp_newpouse/inp_pouse.lay" */
extern float DAT_003940f0;
extern const char *DAT_00396070[5];
extern ElementDef DAT_003961b4[28];
extern int DAT_00396304[2];
void FUN_00109a44(C_001f9a60 *, const char *, int);
void FUN_00108e6c(float, C_001f9a60 *);
Pane *FUN_00109304(C_001f9a60 *, const char *, int);
Element *FUN_00108124(Pane *, const char *);
void FUN_00105570(Element *, int);
}

/* Builds the pause pane: layers, named elements and the two buttons. */
C_001f9a60::C_001f9a60()
{
    FUN_00109a44(this, DAT_0039630c, 0);
    FUN_00108e6c(DAT_003940f0, this);
    for (int i = 0; i < 5; i++) {
        (layer[i] = FUN_00109304(this, DAT_00396070[i], 0))->SetPriority(-2);
    }
    for (int i = 0; i < 28; i++) {
        Element *found = FUN_00108124(layer[DAT_003961b4[i].layer], DAT_003961b4[i].name);
        element[i] = found;
        if (found != 0) {
            FUN_00105570(found, -256);
            DAT_003961b4[i].frame = element[i]->frame;
        }
    }
    for (int i = 0; i < 2; i++) {
        button[i] = element[DAT_00396304[i]]->pane;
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
