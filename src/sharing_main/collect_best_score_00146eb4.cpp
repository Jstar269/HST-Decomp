/* HSTMATCH module=hstp_trans_main.prx start=0x00146eb4 end=0x0014726c symbol=FUN_00146eb4 lang=c++ */
/* Clone of src/eboot/collect_best_score_0013b868.cpp (hstclone.py tag c21sn6s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): scan both animation tracks through the shared model and guard score lookups; exact match verified; names and types await human review. */
#include "hst/umpire.h"

struct Item {
    char pad0[0x260];
    int f260;
};
struct Item2 {
    char pad0[0x454];
    int f454;
};
struct Pl {
    char pad0[0x1d0];
    Obj anim;
    char pad1[0x3d0 - 0x1d0 - 0x160];
    int kind;
    char pad2[0x3d8 - 0x3d4];
    unsigned char f3d8;
    char pad3[0x3dc - 0x3d9];
    int f3dc;
};
struct ScoreGame {
    char pad0[0x188];
    Pl **players;
    unsigned nplayers;
    char pad1[0x1398 - 0x190];
    Item **items;
    unsigned nitems;
    char padx[0x13b0 - 0x13a0];
    Item2 **items2;
    unsigned nitems2;
    char pad2[0x145c - 0x13b8];
    int best;
    char pad3[0x14b8 - 0x1460];
    unsigned char f14b8;
    unsigned char f14b9;
};
extern "C" {
int FUN_0025136c(Item *);
int FUN_002593ec(Item2 *, int *);
int FUN_0014726c(ScoreGame *, int, int);
}

/* Skip the score lookup and its arguments when the caller has no output. */
#define NOTE(G, OUT, A, B) \
    do { \
        if ((OUT) != 0) { \
            int v_ = FUN_0014726c((G), (A), (B)); \
            *(OUT) = v_; \
            if ((G)->best < v_) { \
                (G)->best = v_; \
            } \
        } \
    } while (0)

static inline Item *ItemAt(ScoreGame *g, unsigned i)
{
    return g->items[i];
}
static inline Item2 *Item2At(ScoreGame *g, unsigned i)
{
    return g->items2[i];
}
static inline Pl *PlayerAt(ScoreGame *g, unsigned i)
{
    return g->players[i];
}

extern "C" int FUN_00146eb4(ScoreGame *g, int *out)
{
    int i = 0;
    if (g->nitems != 0) {
        do {
            if (FUN_0025136c(ItemAt(g, i)) != 0) {
                NOTE(g, out, ItemAt(g, i)->f260, 1);
            }
            i++;
        } while (i < g->nitems);
    }
    i = 0;
    if (g->nitems2 != 0) {
        do {
            int q;
            if (FUN_002593ec(Item2At(g, i), &q) != 0) {
                NOTE(g, out, Item2At(g, i)->f454, q);
            }
            i++;
        } while (i < g->nitems2);
    }
    i = 0;
    if (g->nplayers != 0) {
        do {
            Pl *p = PlayerAt(g, i);
            Obj *an = &p->anim;
            if (p->f3dc == 2 && (unsigned)(p->kind - 4) < 2 && p->f3d8 != 0 && !an->IsDone()) {
                NOTE(g, out, p->kind + 200, 2);
            } else if (p->f3d8 != 0 && !an->IsDone() && (p->kind == 6 || p->kind == 1 || (unsigned)(p->kind - 7) < 2)) {
                NOTE(g, out, p->kind + 200, 1);
            } else {
                if (g->f14b9 != 0) {
                    NOTE(g, out, p->kind + 200, 1);
                }
            }
            i++;
        } while (i < g->nplayers);
    }
    if (g->f14b8 != 0) {
        NOTE(g, out, 300, 1);
    }
    int best = g->best;
    if (best > 0) {
        if (out != 0) {
            *out = best;
        }
        return 1;
    }
    return 0;
}
