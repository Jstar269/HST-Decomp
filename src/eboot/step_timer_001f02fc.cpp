/* HSTMATCH module=EBOOT.BIN start=0x001f02fc end=0x001f0560 symbol=FUN_001f02fc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern int DAT_002ee83c;
extern int DAT_002ee840;
extern char DAT_002ee830[];
extern char DAT_0034179c[];
extern PadState *DAT_002cfc8c;
void FUN_001e09dc(ResultPage *, int);
void FUN_001e2990(ResultPage *);
void FUN_001e71c4(ResultPage *, int, int, int);
void FUN_001e744c(ResultPage *);
void FUN_001e28e0(ResultPage *);
void FUN_001e722c(ResultPage *, int, unsigned char, int);
void FUN_001e73d8(ResultPage *);
void FUN_001f9390(ResultStep *);
int FUN_00065740(void *, char *, int);
void FUN_001b1c44(char *, int);
void FUN_001f94ac(ResultStep *);
void FUN_001f3770(ResultStep *);
int FUN_001b2af0(char *, int);
void FUN_001f46b4(ResultStep *, PanelSlot *);
void FUN_001f93dc(ResultStep *);
void FUN_001f461c(ResultStep *, PanelSlot *);
void FUN_001f4ee0(ResultStep *, PanelSlot *);
void FUN_001f94a4(ResultStep *);
void FUN_001f4bfc(ResultStep *);
void FUN_001f47a4(ResultStep *);
}

static inline int ClampCount(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

/* On entry prepare the page. After the initial delay, show the selected rows and wait for input. */
extern "C" void FUN_001f02fc(ResultStep *self)
{
    if (self->phase == 0) {
        self->state = 0;
        self->count = 0;
        FUN_001f9390(self);
        FUN_001e09dc(self->part, 2);
        FUN_001e2990(self->part);
        FUN_001e71c4(self->part, self->shift, 0, 0);
    }
    switch (self->state) {
    case 0:
        if (++self->count > START_DELAY) {
            self->state = 2;
            self->count = 0;
            self->shift = self->nextShift;
            if (self->alternate != 0) {
                self->unk5b8 = FUN_001b2af0(DAT_0034179c, 15);
                FUN_001f461c(self, 0);
                FUN_001f4ee0(self, self->selection);
                FUN_001e722c(self->part, self->shift, self->alternate, 1);
                FUN_001e73d8(self->part);
                FUN_001f94a4(self);
            } else {
                self->unk5b8 = FUN_001b2af0(DAT_0034179c, 14);
                FUN_001f46b4(self, 0);
                FUN_001e722c(self->part, self->shift, self->alternate, 1);
                FUN_001e73d8(self->part);
                FUN_001f93dc(self);
            }
        }
        break;
    case 2: {
        self->count++;
        self->count = ClampCount(self->count, DAT_002ee83c, DAT_002ee840);
        if (self->count == FUN_00065740(self->table->unk90, DAT_002ee830, 1) + 1)
            FUN_001e744c(self->part);
        if (self->count == INPUT_DELAY)
            FUN_001e28e0(self->part);
        if (self->count > INPUT_DELAY) {
            int canAdvance;
            if (self->unk58c != 0)
                canAdvance = 0;
            else
                canAdvance = DAT_002cfc8c->byte8b.st1 == 0;
            if (canAdvance) {
                FUN_001b1c44(DAT_0034179c, 3);
                FUN_001f9390(self);
                FUN_001f94ac(self);
                FUN_001f3770(self);
            }
        }
        break;
    }
    }
    FUN_001f4bfc(self);
    FUN_001f47a4(self);
}
