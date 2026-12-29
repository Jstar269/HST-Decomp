/* HSTMATCH module=hstp_trans_main.prx start=0x001eb244 end=0x001eb3b8 symbol=__ct__11ResultScoreFv lang=c++ */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) of the debug version of src/eboot/screen_ctor_menu_001dd0a4.cpp; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with plain arrays; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"

enum { NODE_COUNT = 3, SPRITE_COUNT = 11 };

/* The score table of the result screen. */
struct ResultScore : B_00102e38 {
    ResultScore();
    virtual ~ResultScore();

    Pane *m_pNode[NODE_COUNT];          /* 0x54 */
    Element *m_pSprite[SPRITE_COUNT];   /* 0x60 */
    int unk8c;                          /* 0x8c */
};

extern "C" {
extern char DAT_003938cc[];         /* "data/menu/result/result_main/result_score.lay" */
extern float DAT_003937bc;
extern const char *DAT_003937e0[NODE_COUNT];
extern ElementDef DAT_00393848[SPRITE_COUNT];
extern int DAT_003e1f60;
void FUN_00109a44(ResultScore *, const char *, int);
void FUN_00108e6c(ResultScore *, float);
Pane *FUN_00109304(ResultScore *, const char *, int);
Element *FUN_00108124(Pane *, const char *);
void FUN_00105570(Element *, int);
int FUN_00100fb0(int);
void FUN_001eb3b8(const char *, ...);
extern const char DAT_003938fc[], DAT_00393934[]; /* the message and the file of an assertion */
extern const char DAT_00393928[], DAT_00393948[]; /* "m_pNode[i]", "m_pSprite[i]" */
}

#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_001eb3b8(DAT_003938fc, text, DAT_00393934, line); for (;;) {} }

/* Loads the layout, finds its nodes and sprites and keeps the frame of every sprite in the table of definitions. */
ResultScore::ResultScore()
{
    FUN_00109a44(this, DAT_003938cc, 0);
    FUN_00108e6c(this, DAT_003937bc);
    for (int i = 0; i < NODE_COUNT; i++) {
        Pane *node = FUN_00109304(this, DAT_003937e0[i], 0);
        m_pNode[i] = node;
        ASSERT(m_pNode[i] != 0, DAT_00393928, 133);
    }
    for (int i = 0; i < SPRITE_COUNT; i++) {
        ElementDef *def = &DAT_00393848[i];
        Element *sprite = FUN_00108124(m_pNode[def->layer], def->name);
        m_pSprite[i] = sprite;
        ASSERT(m_pSprite[i] != 0, DAT_00393948, 138);
        FUN_00105570(sprite, -256);
        def->frame = m_pSprite[i]->frame;
    }
    unk8c = FUN_00100fb0(DAT_003e1f60);
}
