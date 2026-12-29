/* HSTMATCH module=EBOOT.BIN start=0x00224468 end=0x00224600 symbol=__ct__8PageMenuFv lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with typed members and plain loops; exact match verified; names and types await human review. */
#include "hst/page_menu.h"

enum { CHILD_LAYERS = 3, HOOK_SIZE = 124 };

extern "C" {
extern char DAT_002f11c8[];
extern float DAT_002eff88;
extern const char *DAT_002f110c[CHILD_LAYERS];
extern ElementDef DAT_002f115c[PAGE_MENU_NODES];
void FUN_00104118(PageMenu *, const char *, int);
void FUN_00103540(PageMenu *, float);
Pane *FUN_001039d8(PageMenu *, const char *, int);
UiNode *FUN_001026b8(Pane *, const char *);
void *FUN_00000bcc(unsigned int);
void *FUN_001108fc(void *);
}

static inline void SetFrame(UiNode *item, int frame)
{
    item->unk24 = frame;
    item->unk28 = frame;
}

/* Builds the cursor page menu: layers, the nine nodes, and the helper object. */
PageMenu::PageMenu()
{
    hook = 0;
    FUN_00104118(this, DAT_002f11c8, 0);
    FUN_00103540(this, DAT_002eff88);
    for (int i = 0; i < CHILD_LAYERS; i++)
        layer[i] = FUN_001039d8(this, DAT_002f110c[i], 0);
    for (int i = 0; i < PAGE_MENU_NODES; i++) {
        UiNode *found = FUN_001026b8(layer[DAT_002f115c[i].layer], DAT_002f115c[i].name);
        node[i] = found;
        DAT_002f115c[i].frame = found->unk24;
    }
    Pane *cursorPane = (Pane *)node[0]->child;
    unk8c = cursorPane;
    cursorPane->unkd8 = 0;
    cursorPane->unk114 = true;
    SetFrame(node[1], DAT_002f115c[1].frame);
    SetFrame(node[2], DAT_002f115c[2].frame);
    SetFrame(node[5], DAT_002f115c[5].frame + 1);
    SetFrame(node[6], DAT_002f115c[6].frame + 1);
    void *memory = FUN_00000bcc(HOOK_SIZE);
    if (memory != 0)
        memory = FUN_001108fc(memory);
    hook = memory;
    Reset();
}
