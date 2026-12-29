/* HSTMATCH module=hstp_trans_main.prx start=0x0022a434 end=0x0022a5f4 symbol=__ct__10C_0022a434Fv lang=c++ */
/* Clone of src/eboot/headline_pane_ctor_0021aec0.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor, whose `this` keeps the indexing; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"

struct C_0022a434 : B_00102e38 {
    C_0022a434();
    virtual ~C_0022a434();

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
extern char DAT_003983cc[]; /* "data/menu/lobby/lobbyinpane/midashi.lay" */
extern float DAT_00398354;
extern const char *DAT_0039836c[1];
extern ElementDef DAT_00398398[4];
extern int DAT_003983c8[1];
void FUN_00109a44(C_0022a434 *, const char *, int);
void FUN_00108e6c(float, C_0022a434 *);
Pane *FUN_00109304(C_0022a434 *, const char *, int);
Element *FUN_00108124(Pane *, const char *);
void FUN_000224c0(TintColor *out, const TintColor *in, float s);
void FUN_0022a73c(C_0022a434 *);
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
    FUN_000224c0(&out, &in, 0.008f);
    pane->SetTint(out);
}

/* Builds the lobby headline pane. */
C_0022a434::C_0022a434()
{
    FUN_00109a44(this, DAT_003983cc, 1);
    FUN_00108e6c(DAT_00398354, this);
    for (int i = 0; i < 1; i++) {
        (layer[i] = FUN_00109304(this, DAT_0039836c[i], 0))->SetPriority(-3);
    }
    for (int i = 0; i < 4; i++) {
        Element *found = FUN_00108124(layer[DAT_00398398[i].layer], DAT_00398398[i].name);
        element[i] = found;
        DAT_00398398[i].frame = found->frame;
    }
    for (int i = 0; i < 1; i++) {
        text = element[DAT_003983c8[i]]->pane;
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
    FUN_0022a73c(this);
}
