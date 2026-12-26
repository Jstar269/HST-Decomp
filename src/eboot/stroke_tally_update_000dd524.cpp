/* HSTMATCH module=EBOOT.BIN start=0x000dd524 end=0x000dd994 symbol=FUN_000dd524 lang=c++ */
/* Hand-written reconstruction (lane p6, Claude Sonnet 5.6) from the disassembly, starting from the near draft wip/laptop-p6/stroke_tally_update_near_000dd524.cpp (lane q8, after lane p5); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the fastest serve is reached through a getter of the tally and an accessor that holds the player array in a local, and it is spelled out twice (a reference to it folds the array's offset into the field's). */
/* Books a finished point in the match tally: the user's own counters (aces, returns, winners by timing grade), the longest rally and the counters of the player who hit last. */
#define PLAYER_COUNT 4
#define GRADE_COUNT 20

struct PlayerTally {
    char pad00[0x18];
    float fastest_serve;    /* 0x18 */
    char pad1c[0x14];
    int unk30;              /* 0x30 */
    int points;             /* 0x34 */
    int unk38;              /* 0x38 points decided on the first stroke */
    int unk3c;              /* 0x3c points decided on the second stroke */
    int unk40;              /* 0x40 */
    int unk44;              /* 0x44 */
    char pad48[8];
    int by_kind[3];         /* 0x50 points by kind of stroke */
};

struct MatchTally {
    char pad000[0x54];
    PlayerTally player[PLAYER_COUNT];   /* 0x054 */
    PlayerTally &At(int n) { PlayerTally *entries = player; return entries[n]; }
    char pad1c4[0x18];
    unsigned longest_rally;             /* 0x1dc */
    char pad1e0[4];
    int unk1e4;                         /* 0x1e4 */
    int unk1e8;                         /* 0x1e8 */
    char pad1ec[0x14];
    int unk200;                         /* 0x200 */
    int unk204;                         /* 0x204 */
    char pad208[4];
    int graded;                         /* 0x20c */
    int by_grade[GRADE_COUNT];          /* 0x210 counted from the best grade down */
};

struct Player {
    char pad000[0x148];
    int index;              /* 0x148 */
};

struct Game {
    char pad00[0xa0];
    MatchTally *tally;      /* 0xa0 */
    MatchTally *Tally() const { return tally; }
};

struct PointRecord {
    char pad00[0x61];
    unsigned char unk61;    /* 0x61 */
    char pad62[2];
    unsigned char unk64;    /* 0x64 */
    unsigned char unk65;    /* 0x65 */
    unsigned char unk66;    /* 0x66 */
    char pad67;
    int kind;               /* 0x68 */
    int unk6c;              /* 0x6c */
    unsigned char unk70;    /* 0x70 */
    char pad71[7];
    int server;             /* 0x78 */
    int timing;             /* 0x7c */
    float serve_speed;      /* 0x80 */
    unsigned char unk84;    /* 0x84 */
    char pad85[7];
    int unk8c;              /* 0x8c */
    int strokes;            /* 0x90 */
    int unk94;              /* 0x94 */
    char pad98[4];
    int unk9c;              /* 0x9c */
    char pada0[0xc];
    int unkac;              /* 0xac */
};

extern Game *DAT_003386b0;
extern int DAT_00341284, DAT_00341288;
extern "C" Player *FUN_0008882c(Game *);

static inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }
static inline unsigned Max(unsigned a, unsigned b) { return a >= b ? a : b; }

extern "C" void FUN_000dd524(PointRecord *self, int winner)
{
    if (self->strokes <= 0)
        return;

    if (winner == FUN_0008882c(DAT_003386b0)->index && self->strokes > 0) {
        if (self->strokes == 1) {
            if (self->unk8c == 1 && self->unk64)
                DAT_003386b0->tally->unk1e8++;
        } else {
            if (self->unk64 || self->unkac == 0)
                DAT_003386b0->tally->unk1e4++;
            if (DAT_00341284 >= self->timing && self->timing >= DAT_00341288) {
                DAT_003386b0->tally->graded++;
                DAT_003386b0->tally->by_grade[DAT_00341284 - self->timing]++;
            }
            if (self->unk84)
                DAT_003386b0->tally->unk200++;
            if (!self->unk84 && self->unk61 && (self->unk94 ^ 1) == self->unk9c)
                DAT_003386b0->tally->unk204++;
        }
    }

    if (self->server == winner) {
        unsigned &longest = DAT_003386b0->tally->longest_rally;
        unsigned best = longest;
        longest = Max(best, self->strokes / 2);
    }
    if (self->strokes == 1 && self->unk64) {
        DAT_003386b0->Tally()->At(winner).fastest_serve = Max(DAT_003386b0->Tally()->At(winner).fastest_serve, self->serve_speed);
    }
    if (self->unk65)
        DAT_003386b0->tally->player[winner].unk30++;
    if (self->strokes >= 2 && self->unk70)
        DAT_003386b0->tally->player[winner].unk44++;
    if (self->unk66)
        DAT_003386b0->tally->player[winner].unk40++;
    if (self->unk6c != 1) {
        switch (self->kind) {
        case 0:
            DAT_003386b0->tally->player[winner].by_kind[0]++;
            break;
        case 1:
            DAT_003386b0->tally->player[winner].by_kind[1]++;
            break;
        case 2:
            DAT_003386b0->tally->player[winner].by_kind[2]++;
            break;
        }
    }
    if (self->strokes > 0) {
        DAT_003386b0->tally->player[winner].points++;
        if (self->strokes == 1)
            DAT_003386b0->tally->player[winner].unk38++;
        if (self->strokes == 2)
            DAT_003386b0->tally->player[winner].unk3c++;
    }
}
