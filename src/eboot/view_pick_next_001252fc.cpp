/* HSTMATCH module=EBOOT.BIN start=0x001252fc end=0x00125514 symbol=FUN_001252fc lang=c++ */
/* Reconstruction by an AI agent from the disassembly, same scheme as FUN_0027c774; exact match verified; names and types await human review. */
#include "hst/scan_slot.h"

enum { SCAN_SLOTS = 224, CANDIDATES = 16 };

struct Host;
extern "C" {
extern ScanSlot DAT_0033b584[SCAN_SLOTS];
extern Host *DAT_00340284;
extern unsigned DAT_00310fc8;           /* state of the game's random numbers */
unsigned char FUN_00131b54(Host *, int condition, unsigned argument);
int FUN_001318dc(Host *, int target);
}

/* Weight of a row. */
inline int Weight(unsigned i) { return DAT_0033b584[i].f34; }

inline int Random()
{
    DAT_00310fc8 = DAT_00310fc8 * 0x343fd + 0x269ec3;
    return DAT_00310fc8 >> 16 & 0x7fff;
}

/* Picks one of the rows with the id of row `sel` whose conditions hold, by weight; -1 when there is none. */
extern "C" int FUN_001252fc(void *self, int sel)
{
    int result = sel;
    int id = DAT_0033b584[sel].id;
    int count = DAT_0033b584[sel].count;
    int indices[CANDIDATES] = {0};
    int weights[CANDIDATES] = {0};
    int total = 0;
    int n = 0;
    for (int i = 0; i < SCAN_SLOTS; i++) {
        ScanSlot *slot = &DAT_0033b584[i];
        if (slot != 0 && slot->id == id && FUN_00131b54(DAT_00340284, slot->condition[0], slot->arg[0]) &&
            FUN_00131b54(DAT_00340284, slot->condition[1], slot->arg[1]) &&
            (slot->b53 == 0 || FUN_001318dc(DAT_00340284, slot->target[0]) == 0)) {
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
