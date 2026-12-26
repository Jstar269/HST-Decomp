/* HSTMATCH module=EBOOT.BIN start=0x001e995c end=0x001e9c00 symbol=FUN_001e995c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the number of digits is worked out from a count that is always 1, with the formula of the setup function (0x001e8bc4), and only the first of the two inner loops uses the counter of the function. */
/* Moves the score digits of the match panel (single set) to their places, one frame at a time. */
#include "hst/score_panel.h"

enum { ROWS = 2, SETS = 6, FIRST_SETS = 48, FIRST_GAMES = 54 };

/* The score table of a match. */
struct Panel {
    char pad000[0x7c];
    ScoreSprite *sprite[187];           /* 0x07c */
    ScoreText *text[12];                /* 0x368 */
    int count;                          /* 0x398 sets shown */
    int sets[ROWS];                     /* 0x39c */
    int games[ROWS][SETS];              /* 0x3a4 */
    char pad3d4[0x419 - 0x3d4];
    unsigned char lastSetOnly;          /* 0x419 */
    char pad41a[0x440 - 0x41a];
    int frame;                          /* 0x440 */
};

struct Rules {
    char pad00[0xa0];
    int gameSide;                       /* 0xa0 */
    int setSide;                        /* 0xa4 */
};

extern "C" {
extern ScoreSpriteDef DAT_002ec980[];
extern const float DAT_002ed27c;        /* first frame of the movement */
extern const int DAT_002ed2b4;          /* first and last layout */
extern const int DAT_002ed2b8;
extern Rules *DAT_00338b44;
void FUN_000ee510(ScoreSprite *, int, int, int, int);
void FUN_000ffb3c(ScoreSprite *, bool);
}

static inline float Clamp(float v, const int &lo, const int &hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

extern "C" void FUN_001e995c(Panel *self)
{
    int count = 1;
    int *sets = self->sets;
    int (*games)[SETS] = self->games;
    int layout = (int)Clamp(self->frame - DAT_002ed27c, DAT_002ed2b4, DAT_002ed2b8);
    int j;
    for (int i = 0; i < ROWS; i++) {
        int moves = -(DAT_00338b44->setSide == i);
        for (j = 0; j < (count == 1 ? 3 : 1); j++) {
            int n = FIRST_SETS + i * 3 + j;
            self->sprite[n]->SetTile(DAT_002ec980[n].tile + sets[i] + (j == 0 ? moves : 0));
            FUN_000ffb3c(self->sprite[n], 0);
            FUN_000ee510(self->sprite[n], i, j, moves ? layout : 0, 1);
        }
        moves = -(DAT_00338b44->gameSide == i);
        int set = self->lastSetOnly ? self->count - 1 : 0;
        for (int k = 0; k < (count == 1 ? 3 : 1); k++) {
            int n = FIRST_GAMES + i * (count == 1 ? 3 : 1) + k;
            self->sprite[n]->SetTile(DAT_002ec980[n].tile + games[i][set] + (k == 0 ? moves : 0));
            FUN_000ffb3c(self->sprite[n], 0);
            FUN_000ee510(self->sprite[n], i + 2, k, moves ? layout : 0, 1);
        }
    }
    self->frame++;
}
