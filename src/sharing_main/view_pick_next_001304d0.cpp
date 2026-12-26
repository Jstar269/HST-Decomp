/* HSTMATCH module=hstp_trans_main.prx start=0x001304d0 end=0x001306e8 symbol=FUN_001304d0 lang=c++ */
/* Clone of src/eboot/view_pick_next_001252fc.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly, same scheme as FUN_0027c774; exact match verified; names and types await human review. */
#include "hst/scan_slot.h"

enum { SCAN_SLOTS = 224, CANDIDATES = 16 };

struct Host;
extern "C" {
extern ScanSlot DAT_003e48c4[SCAN_SLOTS];
extern Host *DAT_003e95c4;
extern unsigned DAT_003ba2c8;           /* state of the game's random numbers */
unsigned char FUN_0013d10c(Host *, int condition, unsigned argument);
int FUN_0013ce94(Host *, int target);
}

/* Weight of a row. */
inline int Weight(unsigned i) { return DAT_003e48c4[i].f34; }

inline int Random()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
    return DAT_003ba2c8 >> 16 & 0x7fff;
}

/* Picks one of the rows with the id of row `sel` whose conditions hold, by weight; -1 when there is none. */
extern "C" int FUN_001304d0(void *self, int sel)
{
    int result = sel;
    int id = DAT_003e48c4[sel].id;
    int count = DAT_003e48c4[sel].count;
    int indices[CANDIDATES] = {0};
    int weights[CANDIDATES] = {0};
    int total = 0;
    int n = 0;
    for (int i = 0; i < SCAN_SLOTS; i++) {
        ScanSlot *slot = &DAT_003e48c4[i];
        if (slot != 0 && slot->id == id && FUN_0013d10c(DAT_003e95c4, slot->condition[0], slot->arg[0]) &&
            FUN_0013d10c(DAT_003e95c4, slot->condition[1], slot->arg[1]) &&
            (slot->b53 == 0 || FUN_0013ce94(DAT_003e95c4, slot->target[0]) == 0)) {
            indices[n] = i;
            weights[n] = Weight(i);
            total += weights[n];
            n++;
        }
    }
    if (total <= 0)
        return -1;
    int r = Random() % total;
    for (int j = 0; j < count; j++) {
        if (r < weights[j]) {
            result = indices[j];
            break;
        }
        r -= weights[j];
    }
    return result;
}
