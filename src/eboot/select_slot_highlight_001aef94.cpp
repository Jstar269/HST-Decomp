/* HSTMATCH module=EBOOT.BIN start=0x001aef94 end=0x001af0d8 symbol=FUN_001aef94 lang=c++ */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): indexed the highlight panel using the shared character cursor; exact match verified; names and types await human review. */
#include "hst/game_state.h"

extern int DAT_002e2138;
extern int DAT_002e213c;
extern "C" void FUN_001a9e34(int);
extern "C" GameState *FUN_0019d474(void);
extern "C" void FUN_00103628(int, int);
extern "C" void FUN_001abe98(void *);
extern "C" int FUN_001a49dc(GameState *, int);
extern "C" void FUN_000ffb3c(int *, int);

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

struct Node { char pad[16]; int **items; int count; int *&operator[](unsigned i) { return items[i]; } };
struct Sub { int x; Node *node; };
struct Panel { int handle; char pad04[0x18]; Sub sub; };
struct Self { char pad0[4]; int unk04; int *first; int *second; Panel *panel; };

extern "C" void FUN_001aef94(struct Self *self)
{
    FUN_001a9e34(self->unk04);
    int *q = self->first;
    FUN_0019d474();
    FUN_00103628(*q, 0);
    FUN_001abe98(q);
    FUN_00103628(*self->second, 1);
    Panel *p = self->panel;
    FUN_00103628(p->handle, 0);
    GameState *a = FUN_0019d474();
    GameState *b = FUN_0019d474();
    int idx = FUN_001a49dc(b, a->characterCursor) - 1;
    int sel = Clamp(idx, DAT_002e2138, DAT_002e213c);
    Sub *sub = &p->sub;
    Node *node = sub->node;
    int i = 0;
    if (0 < node->count) {
        do {
            FUN_000ffb3c((*node)[i], i != sel);
            i++;
        } while (i < node->count);
    }
    *(*sub->node)[sel] = 0x80808080;
}
