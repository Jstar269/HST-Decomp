/* HSTMATCH module=hstp_trans_main.prx start=0x0010c36c end=0x0010c5bc symbol=FUN_0010c36c lang=c++ */
/* Reconstruction by an AI agent from src/eboot/FUN_00106958.c and the disassembly (lane agy1224p5, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Adds the nodes that take part in the choice to the collection; the last argument marks the last one. */
#include "hst/types.h"
#include "hst/ui_node.h"

typedef struct ChoiceHost {
    NodeHost base;   /* 0x00 */
    char pad18[0xb8];
    int selected;    /* 0xd0 index of the chosen node (used in single mode) */
    int mode;        /* 0xd4 how many nodes take part */
    char group[4];   /* 0xd8 collection the nodes are added to */
} ChoiceHost;

enum {
    MODE_SINGLE = 2,
    MODE_PAIR = 3
};

extern "C" {
extern const char DAT_002d1384[];
extern const char DAT_002d1350[];
extern const char DAT_002d1344[];
void FUN_0010532c(const char *, ...);
void FUN_002910e4(void *, void *, int);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0010532c(DAT_002d1384, text, DAT_002d1344, line); for (;;) {} } } while (0)

static inline void *GetSprite(ChoiceHost *host, int sprite_index)
{
    HST_ASSERT(sprite_index >= 0 && sprite_index < host->base.count, DAT_002d1350, 1014);
    return host->base.nodes[sprite_index];
}

extern "C" void FUN_0010c36c(ChoiceHost *host)
{
    if (host->mode == MODE_SINGLE) {
        FUN_002910e4(host->group, GetSprite(host, host->selected), 1);
    } else if (host->mode == MODE_PAIR) {
        FUN_002910e4(host->group, GetSprite(host, 1), 0);
        FUN_002910e4(host->group, GetSprite(host, 2), 1);
    } else {
        FUN_002910e4(host->group, GetSprite(host, 1), 0);
        FUN_002910e4(host->group, GetSprite(host, 2), 0);
        FUN_002910e4(host->group, GetSprite(host, 3), 0);
        FUN_002910e4(host->group, GetSprite(host, 4), 1);
    }
}
