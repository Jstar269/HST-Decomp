/* HSTMATCH module=hstp_trans_main.prx start=0x00203860 end=0x00203f80 symbol=FUN_00203860 lang=c++ */
/* Reconstruction by an AI agent: port of save_apply_001f5260.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern int DAT_003f39a8;
extern unsigned char DAT_003f4828;
extern int DAT_003f482c;
extern int DAT_003f4830[TOUR_COUNT];
extern int DAT_003f48d0;
void FUN_00209a8c(Prize *);
void *FUN_00000bcc(unsigned size);
void FUN_00000a00(void *);
SaveRecord *FUN_001cc1a4(void *);
SaveRecord *FUN_00177d4c(void);
SlotGrid *FUN_0025e1cc(void *);
SlotGrid *FUN_0025e29c(void);
void FUN_002087cc(Prize *, SaveRecord *);
void FUN_00208924(Prize *, SaveRecord *);
void FUN_00208700(Prize *, SaveRecord *);
void FUN_0020899c(Prize *, int *);
void FUN_00208628(Prize *, SlotGrid *);
int FUN_00209c3c(Prize *);
void FUN_002bd154(SaveRecord *, SlotGrid *);
void FUN_001c9b18(Clock *, int, int);
void FUN_00209ad4(Prize *, int);
}

/* The states of the tournaments in the record, which holds them as plain words for its own assignment. */
struct SaveTours {
    char pad0000[0x1058];
    Clock tours[40];           /* 0x1058 */
};

/* Applies the result of the match to copies of the save data, and finds the tournaments that it unlocks. */
extern "C" void FUN_00203860(Prize *self, bool demo)
{
    FUN_00209a8c(self);
    for (int i = 0; i < TOUR_COUNT; i++) {
        self->before[i] = ((SaveTours *)FUN_00177d4c())->tours[i];
        self->after[i] = self->before[i];
        self->shown[i] = self->before[i];
    }
    int n;
    void *mem = FUN_00000bcc(sizeof(SaveRecord));
    if (mem != 0)
        mem = FUN_001cc1a4(mem);
    SaveRecord *save = (SaveRecord *)mem;
    *save = *FUN_00177d4c();
    mem = FUN_00000bcc(sizeof(SlotGrid));
    if (mem != 0)
        mem = FUN_0025e1cc(mem);
    SlotGrid *grid = (SlotGrid *)mem;
    *grid = *FUN_0025e29c();
    if (self->hasStats)
        FUN_002087cc(self, save);
    if (self->hasCounter)
        FUN_00208924(self, save);
    if (self->hasPrizes)
        FUN_00208700(self, save);
    if (self->hasRating)
        FUN_0020899c(self, save->slots);
    if (self->hasBonus)
        FUN_00208628(self, grid);
    DAT_003f4828 = 0;
    DAT_003f482c = 0;
    switch (DAT_003f39a8) {
    case MODE_TOUR:
        DAT_003f4828 = self->won;
        DAT_003f482c = FUN_00209c3c(self);
        break;
    }
    FUN_002bd154(save, grid);
    for (n = 0; n < DAT_003f48d0; n++)
        FUN_001c9b18(&self->after[DAT_003f4830[n]], 4, 0);
    if (demo) {
        FUN_001c9b18(&self->after[1], 4, 0);
        FUN_001c9b18(&self->after[2], 4, 0);
        FUN_001c9b18(&self->after[3], 4, 0);
    }
    if (save != 0)
        FUN_00000a00(save);
    if (grid != 0)
        FUN_00000a00(grid);
    for (int i = 0; i < TOUR_COUNT; i++) {
        if (SAVE_IS_OWNED(self->after[i].mode) && !SAVE_IS_OWNED(self->before[i].mode)) {
            FUN_00209ad4(self, i);
            self->hasUnlock = 1;
        }
    }
}
