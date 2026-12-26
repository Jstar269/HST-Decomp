/* HSTMATCH module=hstp_trans_main.prx start=0x001f6b08 end=0x001f6e3c symbol=FUN_001f6b08 lang=c++ */
/* Reconstruction by an AI agent: port of score_view_update_001e88c0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/score_view_update_001e88c0.cpp. */
#include "hst/rule_obj.h"

/* Score display copied from the match rule object (DAT_003e1e84). */
struct ScoreView {
    char pad0[0x398];
    int numSets;          /* 0x398 */
    int sets[2];          /* 0x39c */
    int resultGame[2][6]; /* 0x3a4 */
    int mode[2];          /* 0x3d4 */
    int state[2];         /* 0x3dc */
    int tally[2][6];      /* 0x3e4 */
};

extern RuleObj *DAT_003e1e84;

extern "C" {
extern const char DAT_002d9270[], DAT_002d924c[], DAT_002d9244[];
void FUN_001f6e3c(const char *, ...);
bool FUN_000e3144(RuleObj *rule);
unsigned char FUN_000e30f8(RuleObj *rule);
void FUN_000e22ec(RuleObj *rule, int *mode, unsigned char *flag, int *which);
int FUN_000e2c0c(RuleObj *rule, int team);
int FUN_000e2708(RuleObj *rule, int team);
int FUN_000e24b4(RuleObj *rule, int team);
int FUN_000e25dc(RuleObj *rule, int team);
void FUN_001f6b08(ScoreView *self, int init);
}

/* sets won by one side, read through a const reference (the reference keeps retail's load order) */
static inline const int &SetsWon(RuleObj *r, int side) { return r->sets[side]; }
static inline const int &Min(const int &a, const int &b) { return a < b ? a : b; }
static inline int GetResultGame(RuleObj *r, int team, int setNo)
{
    if (!((unsigned)setNo < 6)) {
        FUN_001f6e3c(DAT_002d9270, DAT_002d924c, DAT_002d9244, 138);
        for (;;) {}
    }
    return r->resultGame[team][setNo];
}

void FUN_001f6b08(ScoreView *self, int init)
{
    unsigned char flag;
    int which;
    int half = FUN_000e3144(DAT_003e1e84);
    if (init) {
        int played;
        int total = DAT_003e1e84->numSets;
        int won1 = SetsWon(DAT_003e1e84, 1);
        played = (unsigned char)((half != 0) ^ 1) + (DAT_003e1e84->sets[0] + won1);
        self->numSets = Min(total, played);
    }
    FUN_000e22ec(DAT_003e1e84, self->mode, &flag, &which);
    for (int i = 0; i < 2; i++) {
        self->sets[i] = DAT_003e1e84->sets[i];
        for (int j = 0; j < self->numSets; j++)
            self->resultGame[i][j] = GetResultGame(DAT_003e1e84, i, j);
        if (flag) {
            self->mode[i] = 4;
        } else if (which == 0) {
            self->mode[0] = 5;
            self->mode[1] = 3;
        } else if (which == 1) {
            self->mode[0] = 3;
            self->mode[1] = 5;
        }
        if (FUN_000e2c0c(DAT_003e1e84, i))
            self->state[i] = 3;
        else if (FUN_000e2c0c(DAT_003e1e84, 1 - i))
            self->state[i] = 4;
        else if (FUN_000e2708(DAT_003e1e84, i))
            self->state[i] = 2;
        else if (FUN_000e24b4(DAT_003e1e84, i))
            self->state[i] = 0;
        else if (FUN_000e25dc(DAT_003e1e84, i))
            self->state[i] = 1;
        else
            self->state[i] = -1;
    }
    unsigned char tie = FUN_000e30f8(DAT_003e1e84);
    if (init)
        self->tally[0][0] = FUN_000e30f8(DAT_003e1e84);
    if (!tie && self->tally[0][0]) {
        for (int i = 0; i < 2; i++)
            if (DAT_003e1e84->unka4 == i)
                self->tally[i][self->numSets]++;
    } else if (self->tally[0][0]) {
        self->tally[0][self->numSets] = self->mode[0];
        self->tally[1][self->numSets] = self->mode[1];
    }
}
