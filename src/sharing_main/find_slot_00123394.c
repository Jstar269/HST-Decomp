/* HSTMATCH module=hstp_trans_main.prx start=0x00123394 end=0x00123424 symbol=FUN_00123394 lang=c99 */
/* Clone of src/eboot/find_slot_001181c0.c (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
typedef struct ReplaySlot {
    char pad00[0x38];
    int value;
    char pad3c[0x24];
    unsigned char unk60;
    unsigned char unk61;
    char pad62[0x0e];
} ReplaySlot;

typedef struct ReplayRing {
    char pad00[0x5c];
    int cur;
    int head;
    int tail;
    char pad68[0x18];
    ReplaySlot slots[9];
} ReplayRing;

static inline int FindSlotRev(ReplayRing *self)
{
    int i = self->cur;
    if (i >= 0) {
        for (;;) {
            int empty = (self->slots[i].unk60 != 0) ^ 1;
            if (!empty && self->slots[i].unk61 == 0) {
                return i;
            }
            if (i == self->head) {
                break;
            }
            i = (i + 8) % 9;
        }
    }
    return -1;
}

int FUN_00123394(ReplayRing *self)
{
    int r = -1;
    int i = FindSlotRev(self);
    if (i >= 0) {
        r = self->slots[i].value;
    }
    return r;
}
