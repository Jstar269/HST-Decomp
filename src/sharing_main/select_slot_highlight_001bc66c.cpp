/* HSTMATCH module=hstp_trans_main.prx start=0x001bc66c end=0x001bc7b0 symbol=FUN_001bc66c lang=c++ */
/* Clone of src/eboot/select_slot_highlight_001aef94.cpp (hstclone.py tag c071107) corrected by an AI agent (Codex, gpt-6.3-astra): indexed the highlight panel using the shared character cursor; exact match verified; names and types await human review. */
#include "hst/game_state.h"

extern int DAT_00389a68;
extern int DAT_00389a6c;
extern "C" void FUN_001b7400(int);
extern "C" GameState *FUN_001aa91c(void);
extern "C" void FUN_00108f54(int, int);
extern "C" void FUN_001b9500(void *);
extern "C" int FUN_001b1fa8(GameState *, int);
extern "C" void FUN_00105470(int *, int);

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

struct Node { char pad[16]; int **items; int count; int *&operator[](unsigned i) { return items[i]; } };
struct Sub { int x; Node *node; };
struct Panel { int handle; char pad04[0x18]; Sub sub; };
struct Self { char pad0[4]; int unk04; int *first; int *second; Panel *panel; };

extern "C" void FUN_001bc66c(struct Self *self)
{
    FUN_001b7400(self->unk04);
    int *q = self->first;
    FUN_001aa91c();
    FUN_00108f54(*q, 0);
    FUN_001b9500(q);
    FUN_00108f54(*self->second, 1);
    Panel *p = self->panel;
    FUN_00108f54(p->handle, 0);
    GameState *a = FUN_001aa91c();
    GameState *b = FUN_001aa91c();
    int idx = FUN_001b1fa8(b, a->characterCursor) - 1;
    int sel = Clamp(idx, DAT_00389a68, DAT_00389a6c);
    Sub *sub = &p->sub;
    Node *node = sub->node;
    int i = 0;
    if (0 < node->count) {
        do {
            FUN_00105470((*node)[i], i != sel);
            i++;
        } while (i < node->count);
    }
    *(*sub->node)[sel] = 0x80808080;
}
