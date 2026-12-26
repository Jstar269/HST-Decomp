/* HSTMATCH module=hstp_trans_main.prx start=0x00123318 end=0x00123394 symbol=FUN_00123318 lang=c++ */
/* Clone of src/eboot/ring_scan_00118144.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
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
    int Tail() const { return tail; }
    char pad68[0x18];
    ReplaySlot slots[9];
} ReplayRing;

static inline int FindSlot(ReplayRing *self)
{
    int i = self->head;
    if (i >= 0) {
        while (i != self->Tail()) {
            if (self->slots[i].unk61 == 0) {
                return i;
            }
            i = (i + 1) % 9;
        }
    }
    return -1;
}

extern "C" int FUN_00123318(ReplayRing *self)
{
    int r = -1;
    int i = FindSlot(self);
    if (i >= 0) {
        r = self->slots[i].value;
    }
    return r;
}
