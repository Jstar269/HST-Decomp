/* HSTMATCH module=EBOOT.BIN start=0x000dd994 end=0x000ddbb0 symbol=FUN_000dd994 lang=c++ */
/* Reconstruction by an AI agent: port of rule_point_stats_000e1b54.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
/* Rule.cpp (assert text "m_GetPointTeamNo >= 0", line 0x4e1): per-point statistics counters of the match rule object. */
struct Player {
    char pad0[0x144];
    int side;   /* 0x144 */
};

struct PlayerStats {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    char pad18[0x4c - 0x18];
    int f4c;
    char pad50[0x5c - 0x50];
};

struct MatchRecord {
    char pad0[0x64];
    int teamPoints[2];          /* 0x64 */
    PlayerStats players[2];     /* 0x6c */
    char pad124[0x1fc - 0x124];
    int f1fc;                   /* 0x1fc */
};

struct Game {
    char pad0[0xa0];
    MatchRecord *record;  /* 0xa0 */
};

struct Rule {
    char pad0[0x5f];
    unsigned char f5f;      /* 0x5f */
    char pad60[2];
    unsigned char f62;      /* 0x62 */
    unsigned char f63;      /* 0x63 */
    char pad64[0x78 - 0x64];
    int f78;                /* 0x78 */
    char pad7c[0x90 - 0x7c];
    int f90;                /* 0x90 */
    int f94;                /* 0x94 */
    int f98;                /* 0x98 */
    int m_GetPointTeamNo;   /* 0x9c */
};

extern Game *DAT_003386b0;

extern "C" {
Player *FUN_0008882c(Game *g);
int FUN_000de3f0(Rule *s, int side);
}

extern "C" void FUN_000dd994(Rule *self)
{
    if (FUN_000de3f0(self, FUN_0008882c(DAT_003386b0)->side))
        DAT_003386b0->record->f1fc++;
    if (self->f78 >= 0)
        DAT_003386b0->record->players[self->f78].f4++;

    DAT_003386b0->record->teamPoints[self->m_GetPointTeamNo]++;
    if (self->f94 == self->m_GetPointTeamNo) {
        if (self->f90 == 1) {
            if (!self->f62)
                DAT_003386b0->record->players[self->f98].fc++;
        } else {
            if (!self->f62)
                DAT_003386b0->record->players[self->f98].f8++;
            if (self->f63)
                DAT_003386b0->record->players[self->f98].f4c++;
        }
    } else {
        if (self->f90 >= 2)
            DAT_003386b0->record->players[self->f98].f10++;
        if (self->f5f)
            DAT_003386b0->record->players[self->f98].f14++;
    }
}
