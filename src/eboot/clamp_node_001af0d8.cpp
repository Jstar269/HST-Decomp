/* HSTMATCH module=EBOOT.BIN start=0x001af0d8 end=0x001af218 symbol=FUN_001af0d8 lang=c++ */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): typed panel, child and item selector; exact match verified; names and types await human review. */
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

extern int DAT_002e2138;
extern int DAT_002e213c;

extern "C" {
void FUN_00103628(void *p, int n);
void FUN_000ffb3c(void *p, int n);
void FUN_001ac970(void *p);
GameState *FUN_0019d474(void);
int FUN_001a49dc(GameState *a, int b);
}

static inline int Clamp(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

#pragma opt_strength_reduction off
extern "C" void FUN_001af0d8(Panel *p)
{
    Child *child = p->first;
    FUN_00103628(child->layer, 1);
    FUN_000ffb3c(child->selector.node, 0);
    FUN_00103628(p->second->layer, 1);
    FUN_001ac970(p->unk0c);
    Child *q = p->selection;
    FUN_00103628(q->layer, 1);
    GameState *a = FUN_0019d474();
    GameState *b = FUN_0019d474();
    int n = FUN_001a49dc(b, a->characterCursor) - 1;
    int min = Clamp(n, DAT_002e2138, DAT_002e213c);
    ItemSelector *selector = &q->selector;
    Node *node = q->selector.node;
    for (int i = 0; i < node->count; ++i) {
        FUN_000ffb3c(node->items[i], i != min);
    }
    *selector->node->items[min] = selector->value;
}
