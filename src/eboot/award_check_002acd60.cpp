/* HSTMATCH module=EBOOT.BIN start=0x002acd60 end=0x002ad74c symbol=FUN_002acd60 lang=c++ rodata=0x002cc434 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
enum { COURT_COUNT = 15, FULL = 100, PLAY_TIME = 10800000 };

/* Result on one court (56 bytes). */
struct CourtRow {
    int unk0;
    float distance;        /* 0x04 */
    char pad08[0x38 - 8];
};

struct Record {
    int unk0;
    CourtRow row[COURT_COUNT];  /* 0x0004 */
    char pad034c[0x1054 - 0x34c];
    int rank;              /* 0x1054 */
    char pad1058[0x1388 - 0x1058];
    unsigned win[3];       /* 0x1388 */
    char pad1394[0x13e4 - 0x1394];
    unsigned shot[5];      /* 0x13e4 */

    const CourtRow *Row(int i) const { return i < 0 || i >= COURT_COUNT ? 0 : &row[i]; }
};

struct Save {
    char pad00[0x48];
    unsigned time;         /* 0x48 in frames */
};

struct Rules {
    char pad00[0x50];
    float distance;        /* 0x50 */
};

extern "C" {
extern Save *DAT_003415a8;
extern char DAT_00341c54[];
extern unsigned short DAT_0034a0e2, DAT_0034a0e4, DAT_0034a0e6, DAT_0034a0e8, DAT_0034a0ea, DAT_0034a0ec, DAT_0034a0f0;
extern int DAT_0034a678;   /* game mode */
extern Rules *DAT_0034a77c;
extern unsigned char DAT_0034b4e8;
extern int DAT_0034b4ec;
int FUN_001c062c(Record *);
int FUN_001c0684(Record *);
int FUN_001c06e0(Record *);
int FUN_001c073c(Record *);
int FUN_001c0798(Record *);
int FUN_001c09e8(Record *);
int FUN_001c0a44(Record *);
int FUN_001c0aa0(Record *);
int FUN_0022c1fc(void *);
int FUN_0022c334(void *);
int FUN_0022cb7c(Record *);
int FUN_0024e1d4(int table, int group, int index);
int FUN_0024e230(int table, int group, int index, int extra);
int FUN_0026f4e4(Record *);
int FUN_002ada80(int score);
}

static inline bool Cleared(int table, int court)
{
    bool cleared = true;
    if (!FUN_0024e1d4(table, 1, court) || FUN_0024e230(table, 1, court, 3) != FULL)
        cleared = false;
    return cleared;
}

/* Whether the condition of one award is met by the record of the user. */
extern "C" unsigned char FUN_002acd60(Record *self, int table, unsigned award)
{
    bool met = false;
    switch (award) {
    case 0:
        if (self->shot[0] >= FULL)
            met = true;
        break;
    case 1:
        if (self->shot[1] >= FULL)
            met = true;
        break;
    case 2:
        if (self->shot[2] >= FULL)
            met = true;
        break;
    case 3:
        if (self->shot[3] >= FULL)
            met = true;
        break;
    case 4:
        if (self->shot[4] >= FULL)
            met = true;
        break;
    case 5:
        if (DAT_003415a8->time >= PLAY_TIME)
            met = true;
        break;
    case 6:
        if (self->rank == 16)
            met = true;
        break;
    case 7:
        if (DAT_0034a678 == 42 && DAT_0034b4e8 && FUN_0022c1fc(DAT_00341c54))
            met = true;
        break;
    case 8: {
        bool all = true;
        for (int i = 0; i < COURT_COUNT; i++) {
            int grade = FUN_002ada80(FUN_0024e230(table, 1, i, 3));
            if (grade != 3 && grade != 4 && grade != 5)
                all = false;
        }
        if (all)
            met = true;
        break;
    }
    case 39: {
        bool all = true;
        for (int i = 0; i < COURT_COUNT; i++) {
            int score = FUN_0024e230(table, 1, i, 3);
            if (FUN_002ada80(score) != 5 || score != FULL)
                all = false;
        }
        if (all)
            met = true;
        break;
    }
    case 9:
        if (self->win[2] >= FULL)
            met = true;
        break;
    case 10:
        if (self->win[0] >= FULL)
            met = true;
        break;
    case 11:
        if (self->win[1] >= FULL)
            met = true;
        break;
    case 12: {
        bool all = true;
        if (DAT_0034a0e2 != FUN_001c062c(self))
            all = false;
        if (DAT_0034a0e4 != FUN_001c0684(self))
            all = false;
        if (DAT_0034a0e6 != FUN_001c06e0(self))
            all = false;
        if (DAT_0034a0e8 != FUN_001c073c(self))
            all = false;
        if (DAT_0034a0ea != FUN_001c0798(self))
            all = false;
        if (DAT_0034a0ec != FUN_001c09e8(self))
            all = false;
        if (FUN_001c0a44(self) != 8)
            all = false;
        if (DAT_0034a0f0 != FUN_001c0aa0(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 13: {
        bool all = true;
        if (DAT_0034a0e2 != FUN_001c062c(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 14: {
        bool all = true;
        if (DAT_0034a0ec != FUN_001c09e8(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 15: {
        bool all = true;
        if (FUN_001c0a44(self) != 8)
            all = false;
        if (all)
            met = true;
        break;
    }
    case 16: {
        bool all = true;
        if (DAT_0034a0ea != FUN_001c0798(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 17: {
        bool all = true;
        if (DAT_0034a0e4 != FUN_001c0684(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 18: {
        bool all = true;
        if (DAT_0034a0e6 != FUN_001c06e0(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 19: {
        bool all = true;
        if (DAT_0034a0e8 != FUN_001c073c(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 20:
        if (FUN_0026f4e4(self))
            met = true;
        break;
    case 38:
        if (DAT_0034a678 == 42 && DAT_0034b4ec == FULL && FUN_0022c334(DAT_00341c54))
            met = true;
        break;
    case 21:
        if (FUN_0022cb7c(self))
            met = true;
        break;
    case 22: {
        float limit = DAT_0034a77c->distance;
        bool all = true;
        for (int i = 0; i < COURT_COUNT; i++) {
            if (self->Row(i)->distance < limit)
                all = false;
        }
        if (all)
            met = true;
        break;
    }
    case 23:
        met = Cleared(table, 0);
        break;
    case 24:
        met = Cleared(table, 1);
        break;
    case 25:
        met = Cleared(table, 2);
        break;
    case 26:
        met = Cleared(table, 3);
        break;
    case 27:
        met = Cleared(table, 4);
        break;
    case 28:
        met = Cleared(table, 5);
        break;
    case 29:
        met = Cleared(table, 6);
        break;
    case 30:
        met = Cleared(table, 7);
        break;
    case 31:
        met = Cleared(table, 8);
        break;
    case 32:
        met = Cleared(table, 9);
        break;
    case 33:
        met = Cleared(table, 10);
        break;
    case 34:
        met = Cleared(table, 11);
        break;
    case 35:
        met = Cleared(table, 12);
        break;
    case 36:
        met = Cleared(table, 13);
        break;
    case 37:
        met = Cleared(table, 14);
        break;
    }
    return met;
}
