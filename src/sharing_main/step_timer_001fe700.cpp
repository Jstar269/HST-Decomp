/* HSTMATCH module=hstp_trans_main.prx start=0x001fe700 end=0x001fe964 symbol=FUN_001fe700 lang=c++ */
/* Reconstruction by an AI agent: port of step_timer_001f02fc.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
#include "hst/pad_state.h"
#include "hst/result_page.h"
#include "hst/prize_screen.h"
#include "hst/slot_panel.h"

enum { START_DELAY = 40, INPUT_DELAY = 10 };

struct ResultStep {
    char pad0[0x44];
    int phase;
    char pad48[0x3c4 - 0x48];
    PanelSlot *selection;
    char pad3c8[0x510 - 0x3c8];
    ResultPage *part;
    char pad514[0x584 - 0x514];
    PrizeInner *table;
    char pad588[0x58c - 0x588];
    unsigned char unk58c;
    char pad58d[0x5b8 - 0x58d];
    int unk5b8;
    char pad5bc[0x1038 - 0x5bc];
    int state;
    char pad103c[0x1040 - 0x103c];
    unsigned nextShift;
    unsigned shift;
    unsigned char alternate;
    char pad1049[0x104c - 0x1049];
    int count;
};

extern "C" {
extern int DAT_003967e4;
extern int DAT_003967e8;
extern char DAT_003967d8[];
extern char DAT_003eaad8[];
extern PadState *DAT_003751d4;
void FUN_001eec00(ResultPage *, int);
void FUN_001f0be4(ResultPage *);
void FUN_001f53dc(ResultPage *, int, int, int);
void FUN_001f5664(ResultPage *);
void FUN_001f0b34(ResultPage *);
void FUN_001f5444(ResultPage *, int, unsigned char, int);
void FUN_001f55f0(ResultPage *);
void FUN_00207a48(ResultStep *);
int FUN_00066a84(void *, char *, int);
void FUN_001bfc3c(char *, int);
void FUN_00207b64(ResultStep *);
void FUN_00201c30(ResultStep *);
int FUN_001c0bb0(char *, int);
void FUN_00202c44(ResultStep *, PanelSlot *);
void FUN_00207a94(ResultStep *);
void FUN_00202bac(ResultStep *, PanelSlot *);
void FUN_002034e0(ResultStep *, PanelSlot *);
void FUN_00207b5c(ResultStep *);
void FUN_002031c4(ResultStep *);
void FUN_00202d34(ResultStep *);
}

static inline int ClampCount(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

extern "C" void FUN_001fe700(ResultStep *self)
{
    if (self->phase == 0) {
        self->state = 0;
        self->count = 0;
        FUN_00207a48(self);
        FUN_001eec00(self->part, 2);
        FUN_001f0be4(self->part);
        FUN_001f53dc(self->part, self->shift, 0, 0);
    }
    switch (self->state) {
    case 0:
        if (++self->count > START_DELAY) {
            self->state = 2;
            self->count = 0;
            self->shift = self->nextShift;
            if (self->alternate != 0) {
                self->unk5b8 = FUN_001c0bb0(DAT_003eaad8, 15);
                FUN_00202bac(self, 0);
                FUN_002034e0(self, self->selection);
                FUN_001f5444(self->part, self->shift, self->alternate, 1);
                FUN_001f55f0(self->part);
                FUN_00207b5c(self);
            } else {
                self->unk5b8 = FUN_001c0bb0(DAT_003eaad8, 14);
                FUN_00202c44(self, 0);
                FUN_001f5444(self->part, self->shift, self->alternate, 1);
                FUN_001f55f0(self->part);
                FUN_00207a94(self);
            }
        }
        break;
    case 2: {
        self->count++;
        self->count = ClampCount(self->count, DAT_003967e4, DAT_003967e8);
        if (self->count == FUN_00066a84(self->table->unk90, DAT_003967d8, 1) + 1)
            FUN_001f5664(self->part);
        if (self->count == INPUT_DELAY)
            FUN_001f0b34(self->part);
        if (self->count > INPUT_DELAY) {
            int canAdvance;
            if (self->unk58c != 0)
                canAdvance = 0;
            else
                canAdvance = DAT_003751d4->byte8b.st1 == 0;
            if (canAdvance) {
                FUN_001bfc3c(DAT_003eaad8, 3);
                FUN_00207a48(self);
                FUN_00207b64(self);
                FUN_00201c30(self);
            }
        }
        break;
    }
    }
    FUN_002031c4(self);
    FUN_00202d34(self);
}
