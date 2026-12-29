/* HSTMATCH module=hstp_trans_main.prx start=0x001bc7b0 end=0x001bc8f0 symbol=FUN_001bc7b0 lang=c++ */
/* Clone of src/eboot/clamp_node_001af0d8.cpp (hstclone.py tag dsn45): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): typed panel, child and item selector; exact match verified; names and types await human review. */
#include "hst/game_state.h"

typedef struct Node {
    char pad00[0x10];
    int **items;
    int count;
} Node;

typedef struct ItemSelector {
    int unk00;
    Node *node;
    int value;
} ItemSelector;

typedef struct Child {
    void *layer;
    char pad04[0x18];
    ItemSelector selector;
} Child;

typedef struct Panel {
    char pad00[4];
    Child *first;
    Child *second;
    void *unk0c;
    Child *selection;
} Panel;

extern int DAT_00389a68;
extern int DAT_00389a6c;

extern "C" {
void FUN_00108f54(void *p, int n);
void FUN_00105470(void *p, int n);
void FUN_001b9fd8(void *p);
GameState *FUN_001aa91c(void);
int FUN_001b1fa8(GameState *a, int b);
}

static inline int Clamp(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

#pragma opt_strength_reduction off
extern "C" void FUN_001bc7b0(Panel *p)
{
    Child *child = p->first;
    FUN_00108f54(child->layer, 1);
    FUN_00105470(child->selector.node, 0);
    FUN_00108f54(p->second->layer, 1);
    FUN_001b9fd8(p->unk0c);
    Child *q = p->selection;
    FUN_00108f54(q->layer, 1);
    GameState *a = FUN_001aa91c();
    GameState *b = FUN_001aa91c();
    int n = FUN_001b1fa8(b, a->characterCursor) - 1;
    int min = Clamp(n, DAT_00389a68, DAT_00389a6c);
    ItemSelector *selector = &q->selector;
    Node *node = q->selector.node;
    for (int i = 0; i < node->count; ++i) {
        FUN_00105470(node->items[i], i != min);
    }
    *selector->node->items[min] = selector->value;
}
