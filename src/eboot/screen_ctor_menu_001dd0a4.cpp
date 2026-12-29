/* HSTMATCH module=EBOOT.BIN start=0x001dd0a4 end=0x001dd1c0 symbol=__ct__11ResultScoreFv lang=c++ */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/menu_result_ctor_001dd0a4.cpp, restructured; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with plain arrays; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"

enum { NODE_COUNT = 3, SPRITE_COUNT = 11 };

/* The score table of the result screen. The Sharing build names its two arrays m_pNode and m_pSprite. */
struct ResultScore : B_00102e38 {
    ResultScore();
    virtual ~ResultScore();

    Pane *node[NODE_COUNT];         /* 0x54 */
    Element *sprite[SPRITE_COUNT];  /* 0x60 */
    int unk8c;                      /* 0x8c */
};

extern "C" {
extern char DAT_002eba1c[];         /* "data/menu/result/result_main/result_score.lay" */
extern float DAT_002eb90c;
extern const char *DAT_002eb930[NODE_COUNT];
extern ElementDef DAT_002eb998[SPRITE_COUNT];
extern int DAT_00338c20;
void FUN_00104118(ResultScore *, const char *, int);
void FUN_00103540(ResultScore *, float);
Pane *FUN_001039d8(ResultScore *, const char *, int);
Element *FUN_001026b8(Pane *, const char *);
void FUN_000ffc3c(Element *, int);
int FUN_000fb874(int);
}

/* Loads the layout, finds its nodes and sprites and keeps the frame of every sprite in the table of definitions. */
ResultScore::ResultScore()
{
    FUN_00104118(this, DAT_002eba1c, 0);
    FUN_00103540(this, DAT_002eb90c);
    for (int i = 0; i < NODE_COUNT; i++) {
        node[i] = FUN_001039d8(this, DAT_002eb930[i], 0);
    }
    for (int i = 0; i < SPRITE_COUNT; i++) {
        ElementDef *def = &DAT_002eb998[i];
        Element *found = FUN_001026b8(node[def->layer], def->name);
        sprite[i] = found;
        FUN_000ffc3c(found, -256);
        def->frame = sprite[i]->frame;
    }
    unk8c = FUN_000fb874(DAT_00338c20);
}
