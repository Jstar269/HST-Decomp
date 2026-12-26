/* HSTMATCH module=hstp_trans_main.prx start=0x002bc51c end=0x002bcf08 symbol=FUN_002bc51c lang=c++ rodata=0x002dc720 */
/* Reconstruction by an AI agent: port of award_check_002acd60.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern Save *DAT_003ea8e8;
extern char DAT_003eaf8c[];
extern unsigned short DAT_003f341a, DAT_003f341c, DAT_003f341e, DAT_003f3420, DAT_003f3422, DAT_003f3424, DAT_003f3428;
extern int DAT_003f39a8;   /* game mode */
extern Rules *DAT_003f3aac;
extern unsigned char DAT_003f4828;
extern int DAT_003f482c;
int FUN_001ce840(Record *);
int FUN_001ce898(Record *);
int FUN_001ce8f4(Record *);
int FUN_001ce950(Record *);
int FUN_001ce9ac(Record *);
int FUN_001cebfc(Record *);
int FUN_001cec58(Record *);
int FUN_001cecb4(Record *);
int FUN_0023bcb0(void *);
int FUN_0023be14(void *);
int FUN_0023cc80(Record *);
int FUN_0025e40c(int table, int group, int index);
int FUN_0025e468(int table, int group, int index, int extra);
int FUN_00280524(Record *);
int FUN_002bd2a8(int score);
}

static inline bool Cleared(int table, int court)
{
    bool cleared = true;
    if (!FUN_0025e40c(table, 1, court) || FUN_0025e468(table, 1, court, 3) != FULL)
        cleared = false;
    return cleared;
}

/* Whether the condition of one award is met by the record of the user. */
extern "C" unsigned char FUN_002bc51c(Record *self, int table, unsigned award)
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
        if (DAT_003ea8e8->time >= PLAY_TIME)
            met = true;
        break;
    case 6:
        if (self->rank == 16)
            met = true;
        break;
    case 7:
        if (DAT_003f39a8 == 42 && DAT_003f4828 && FUN_0023bcb0(DAT_003eaf8c))
            met = true;
        break;
    case 8: {
        bool all = true;
        for (int i = 0; i < COURT_COUNT; i++) {
            int grade = FUN_002bd2a8(FUN_0025e468(table, 1, i, 3));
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
            int score = FUN_0025e468(table, 1, i, 3);
            if (FUN_002bd2a8(score) != 5 || score != FULL)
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
        if (DAT_003f341a != FUN_001ce840(self))
            all = false;
        if (DAT_003f341c != FUN_001ce898(self))
            all = false;
        if (DAT_003f341e != FUN_001ce8f4(self))
            all = false;
        if (DAT_003f3420 != FUN_001ce950(self))
            all = false;
        if (DAT_003f3422 != FUN_001ce9ac(self))
            all = false;
        if (DAT_003f3424 != FUN_001cebfc(self))
            all = false;
        if (FUN_001cec58(self) != 8)
            all = false;
        if (DAT_003f3428 != FUN_001cecb4(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 13: {
        bool all = true;
        if (DAT_003f341a != FUN_001ce840(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 14: {
        bool all = true;
        if (DAT_003f3424 != FUN_001cebfc(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 15: {
        bool all = true;
        if (FUN_001cec58(self) != 8)
            all = false;
        if (all)
            met = true;
        break;
    }
    case 16: {
        bool all = true;
        if (DAT_003f3422 != FUN_001ce9ac(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 17: {
        bool all = true;
        if (DAT_003f341c != FUN_001ce898(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 18: {
        bool all = true;
        if (DAT_003f341e != FUN_001ce8f4(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 19: {
        bool all = true;
        if (DAT_003f3420 != FUN_001ce950(self))
            all = false;
        if (all)
            met = true;
        break;
    }
    case 20:
        if (FUN_00280524(self))
            met = true;
        break;
    case 38:
        if (DAT_003f39a8 == 42 && DAT_003f482c == FULL && FUN_0023be14(DAT_003eaf8c))
            met = true;
        break;
    case 21:
        if (FUN_0023cc80(self))
            met = true;
        break;
    case 22: {
        float limit = DAT_003f3aac->distance;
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
