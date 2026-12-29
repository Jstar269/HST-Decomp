/* HSTMATCH module=EBOOT.BIN start=0x0021aec0 end=0x0021b080 symbol=__ct__10C_0021aec0Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor, whose `this` keeps the indexing; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"

struct C_0021aec0 : B_00102e38 {
    C_0021aec0();
    virtual ~C_0021aec0();

    int unk54;
    int unk58;
    char pad5c[0x64 - 0x5c];
    Pane *layer[1];       /* 0x64 */
    Element *element[4];  /* 0x68 */
    Pane *text;           /* 0x78 */
    int left;             /* 0x7c */
    int top;              /* 0x80 */
    int right;            /* 0x84 */
    int bottom;           /* 0x88 */
    int unk8c;
};

extern "C" {
extern char DAT_002f0000[]; /* "data/menu/lobby/lobbyinpane/midashi.lay" */
extern float DAT_002eff88;
extern const char *DAT_002effa0[1];
extern ElementDef DAT_002effcc[4];
extern int DAT_002efffc[1];
void FUN_00104118(C_0021aec0 *, const char *, int);
void FUN_00103540(float, C_0021aec0 *);
Pane *FUN_001039d8(C_0021aec0 *, const char *, int);
Element *FUN_001026b8(Pane *, const char *);
void FUN_00022498(TintColor *out, const TintColor *in, float s);
void FUN_0021b1c8(C_0021aec0 *);
}

static inline void SetColor(Pane *pane, unsigned color)
{
    pane->color = color;
    TintColor in;
    TintColor out;
    in.x = color & 0xff;
    in.y = (color >> 8) & 0xff;
    in.z = (color >> 16) & 0xff;
    in.w = (color >> 24) & 0xff;
    FUN_00022498(&out, &in, 0.008f);
    pane->SetTint(out);
}

/* Builds the lobby headline pane. */
C_0021aec0::C_0021aec0()
{
    FUN_00104118(this, DAT_002f0000, 1);
    FUN_00103540(DAT_002eff88, this);
    for (int i = 0; i < 1; i++) {
        (layer[i] = FUN_001039d8(this, DAT_002effa0[i], 0))->SetPriority(-3);
    }
    for (int i = 0; i < 4; i++) {
        Element *found = FUN_001026b8(layer[DAT_002effcc[i].layer], DAT_002effcc[i].name);
        element[i] = found;
        DAT_002effcc[i].frame = found->frame;
    }
    for (int i = 0; i < 1; i++) {
        text = element[DAT_002efffc[i]]->pane;
        SetColor(text, 0x80808080);
        text->SetPriority(-2);
    }
    unk54 = -999;
    unk58 = -999;
    unk8c = 0;
    left = element[1]->x;
    top = element[1]->y;
    right = element[3]->x;
    bottom = element[3]->y;
    FUN_0021b1c8(this);
}
