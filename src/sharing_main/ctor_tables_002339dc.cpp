/* HSTMATCH module=hstp_trans_main.prx start=0x002339dc end=0x00233b74 symbol=__ct__8PageMenuFv lang=c++ */
/* Clone of src/eboot/ctor_tables_00224468.cpp (hstclone.py tag ds1011s): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with typed members and plain loops; exact match verified; names and types await human review. */
#include "hst/page_menu.h"

enum { CHILD_LAYERS = 3, HOOK_SIZE = 124 };

extern "C" {
extern char DAT_00399594[];
extern float DAT_00398354;
extern const char *DAT_003994d8[CHILD_LAYERS];
extern ElementDef DAT_00399528[PAGE_MENU_NODES];
void FUN_00109a44(PageMenu *, const char *, int);
void FUN_00108e6c(PageMenu *, float);
Pane *FUN_00109304(PageMenu *, const char *, int);
UiNode *FUN_00108124(Pane *, const char *);
void *FUN_00000bcc(unsigned int);
void *FUN_001196d8(void *);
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
    FUN_00109a44(this, DAT_00399594, 0);
    FUN_00108e6c(this, DAT_00398354);
    for (int i = 0; i < CHILD_LAYERS; i++)
        layer[i] = FUN_00109304(this, DAT_003994d8[i], 0);
    for (int i = 0; i < PAGE_MENU_NODES; i++) {
        UiNode *found = FUN_00108124(layer[DAT_00399528[i].layer], DAT_00399528[i].name);
        node[i] = found;
        DAT_00399528[i].frame = found->unk24;
    }
    Pane *cursorPane = (Pane *)node[0]->child;
    unk8c = cursorPane;
    cursorPane->unkd8 = 0;
    cursorPane->unk114 = true;
    SetFrame(node[1], DAT_00399528[1].frame);
    SetFrame(node[2], DAT_00399528[2].frame);
    SetFrame(node[5], DAT_00399528[5].frame + 1);
    SetFrame(node[6], DAT_00399528[6].frame + 1);
    void *memory = FUN_00000bcc(HOOK_SIZE);
    if (memory != 0)
        memory = FUN_001196d8(memory);
    hook = memory;
    Reset();
}
