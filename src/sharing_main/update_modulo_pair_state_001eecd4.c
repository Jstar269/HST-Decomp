/* HSTMATCH module=hstp_trans_main.prx start=0x001eecd4 end=0x001eedc4 symbol=FUN_001eecd4 lang=c99 */
/* Clone of src/eboot/update_modulo_pair_state_001e0ab0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
/* Derived from a generated candidate (tag: a1) */
#include "hst/result_scene.h"
#include "hst/adhoc_net.h"

/* The two parts as far as this function sees them. */
typedef struct PartAt40 {
    char pad00[0x54];
    int unk54;      /* 0x54 */
} PartAt40;
typedef struct PartAt3c {
    char pad00[0x8c];
    int unk8c;      /* 0x8c */
} PartAt3c;

struct Arr6 {
    int v[6];
};
extern struct Arr6 DAT_00393a28;
extern AdhocNet *DAT_003e1e04;
extern void FUN_001f8d7c(int, int, int);

/* Store the pair index in the part at 0x40, then pass the matching table entries (index and 5 - index) on,
   paired with the parity of a counter. */
void FUN_001eecd4(ResultScene *self, int index)
{
    int count;
    int parity;
    struct Arr6 table;

    ((PartAt40 *)self->part40)->unk54 = index;
    table = DAT_00393a28;
    if (DAT_003e1e04 != 0) {
        count = DAT_003e1e04->unk198;
    } else {
        count = 0;
    }
    parity = count % 2;
    FUN_001f8d7c(((PartAt3c *)self->part3c)->unk8c, parity, table.v[index]);
    FUN_001f8d7c(((PartAt3c *)self->part3c)->unk8c, parity ^ 1, table.v[5 - index]);
}
