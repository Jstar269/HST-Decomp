/* HSTMATCH module=EBOOT.BIN start=0x001f5260 end=0x001f5980 symbol=FUN_001f5260 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/save_record.h"

/* State of a tournament and when it was reached; not plain data, so an assignment copies member by member. */
struct ClockDate {
    float word[4];
};

struct Clock {
    unsigned char mode;
    ClockDate date;
    Clock();
};

/* Table of 256 bytes that follows the player record in the save data. */
struct SlotGrid {
    SavePair cells[96];        /* 0x00 */
    int unkc0;
    int unkc4;
    int records[14];           /* 0xc8 */
    SlotGrid();
};

struct Prize {
    char pad0000[0x521];
    unsigned char won;         /* 0x0521 */
    char pad0522[0x598 - 0x522];
    unsigned char hasUnlock;   /* 0x0598 */
    char pad0599[0x5a5 - 0x599];
    unsigned char hasBonus;    /* 0x05a5 */
    unsigned char hasStats;    /* 0x05a6 */
    char pad05a7[0x5a9 - 0x5a7];
    unsigned char hasCounter;  /* 0x05a9 */
    char pad05aa;
    unsigned char hasRating;   /* 0x05ab */
    unsigned char hasPrizes;   /* 0x05ac */
    char pad05ad[0x630 - 0x5ad];
    Clock before[40];          /* 0x0630 */
    Clock after[40];           /* 0x0950 */
    Clock shown[40];           /* 0x0c70 */
};

enum { TOUR_COUNT = 40, MODE_TOUR = 42 };

extern "C" {
extern int DAT_0034a678;
extern unsigned char DAT_0034b4e8;
extern int DAT_0034b4ec;
extern int DAT_0034b4f0[TOUR_COUNT];
extern int DAT_0034b590;
void FUN_001fb374(Prize *);
void *FUN_00000bcc(unsigned size);
void FUN_00000a00(void *);
SaveRecord *FUN_001be450(void *);
SaveRecord *FUN_0016bb88(void);
SlotGrid *FUN_0024df94(void *);
SlotGrid *FUN_0024e064(void);
void FUN_001fa0e4(Prize *, SaveRecord *);
void FUN_001fa23c(Prize *, SaveRecord *);
void FUN_001fa018(Prize *, SaveRecord *);
void FUN_001fa2b4(Prize *, int *);
void FUN_001f9f70(Prize *, SlotGrid *);
int FUN_001fb524(Prize *);
void FUN_002ad998(SaveRecord *, SlotGrid *);
void FUN_001bbd30(Clock *, int, int);
void FUN_001fb3bc(Prize *, int);
}

/* The states of the tournaments in the record, which holds them as plain words for its own assignment. */
struct SaveTours {
    char pad0000[0x1058];
    Clock tours[40];           /* 0x1058 */
};

/* Applies the result of the match to copies of the save data, and finds the tournaments that it unlocks. */
extern "C" void FUN_001f5260(Prize *self, bool demo)
{
    FUN_001fb374(self);
    for (int i = 0; i < TOUR_COUNT; i++) {
        self->before[i] = ((SaveTours *)FUN_0016bb88())->tours[i];
        self->after[i] = self->before[i];
        self->shown[i] = self->before[i];
    }
    int n;
    void *mem = FUN_00000bcc(sizeof(SaveRecord));
    if (mem != 0)
        mem = FUN_001be450(mem);
    SaveRecord *save = (SaveRecord *)mem;
    *save = *FUN_0016bb88();
    mem = FUN_00000bcc(sizeof(SlotGrid));
    if (mem != 0)
        mem = FUN_0024df94(mem);
    SlotGrid *grid = (SlotGrid *)mem;
    *grid = *FUN_0024e064();
    if (self->hasStats)
        FUN_001fa0e4(self, save);
    if (self->hasCounter)
        FUN_001fa23c(self, save);
    if (self->hasPrizes)
        FUN_001fa018(self, save);
    if (self->hasRating)
        FUN_001fa2b4(self, save->slots);
    if (self->hasBonus)
        FUN_001f9f70(self, grid);
    DAT_0034b4e8 = 0;
    DAT_0034b4ec = 0;
    switch (DAT_0034a678) {
    case MODE_TOUR:
        DAT_0034b4e8 = self->won;
        DAT_0034b4ec = FUN_001fb524(self);
        break;
    }
    FUN_002ad998(save, grid);
    for (n = 0; n < DAT_0034b590; n++)
        FUN_001bbd30(&self->after[DAT_0034b4f0[n]], 4, 0);
    if (demo) {
        FUN_001bbd30(&self->after[1], 4, 0);
        FUN_001bbd30(&self->after[2], 4, 0);
        FUN_001bbd30(&self->after[3], 4, 0);
    }
    if (save != 0)
        FUN_00000a00(save);
    if (grid != 0)
        FUN_00000a00(grid);
    for (int i = 0; i < TOUR_COUNT; i++) {
        if (SAVE_IS_OWNED(self->after[i].mode) && !SAVE_IS_OWNED(self->before[i].mode)) {
            FUN_001fb3bc(self, i);
            self->hasUnlock = 1;
        }
    }
}
