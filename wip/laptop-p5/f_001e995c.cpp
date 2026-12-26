/* HSTMATCH module=EBOOT.BIN start=0x001e995c end=0x001e9c00 symbol=FUN_001e995c lang=c++ */
/* NOTE */
{{g:|~|#pragma opt_strength_reduction off
}}
#include "hst/name_panel.h"

struct NameTurn {
    char pad00[0xa0];
    int receiver;                       /* 0xa0 */
    int server;                         /* 0xa4 */
};

extern "C" {
extern const ScoreSpriteDef DAT_002ec980[];
extern float DAT_002ed27c;
extern int DAT_002ed2b4;
extern int DAT_002ed2b8;
extern NameTurn *DAT_00338b44;
void FUN_000ee510(ScoreSprite *, int, int, int, int);
void FUN_000ffb3c(ScoreSprite *, bool);
}

static inline float Clamp(float v, const int &lo, const int &hi)
{
    if (v < (float)lo)
        return (float)lo;
    if ((float)hi < v)
        return (float)hi;
    return v;
}

static inline const ScoreSpriteDef &Def({{i:int|~|unsigned}} i) { return DAT_002ec980[i]; }
static inline ScoreSprite *&Sprite(NamePanel *self, {{i:int|~|unsigned}} i) { return self->sprite[i]; }

/* Shows the digits of the sets and of the current set, the server's and the receiver's in their flashing form. */
extern "C" void FUN_001e995c(NamePanel *self)
{
    int flash = (int)Clamp((float)self->frame - DAT_002ed27c, DAT_002ed2b4, DAT_002ed2b8);
    for (int i = 0; i < SCORE_SIDES; i++) {
        {{s:int turn = -(DAT_00338b44->server == i);
        for ({{j:int|~|unsigned}} j = 0; j < 3; j++) {
            int n = 48 + i * 3 + j;
            ScoreSprite *&sprite = Sprite(self, n);
            sprite->SetTile(Def(n).tile + self->sets[i] + (j == 0 ? turn : 0));
            FUN_000ffb3c(self->sprite[n], false);
            FUN_000ee510(sprite, i, j, turn ? flash : 0, 1);
        }
        turn = -(DAT_00338b44->receiver == i);
        int set = self->lastSetOnly ? self->count - 1 : 0;
        for ({{j:int|~|unsigned}} j = 0; j < 3; j++) {
            int n = 54 + i * 3 + j;
            ScoreSprite *&sprite = Sprite(self, n);
            sprite->SetTile(Def(n).tile + self->resultGame[i][set] + (j == 0 ? turn : 0));
            FUN_000ffb3c(self->sprite[n], false);
            FUN_000ee510(sprite, i + 2, j, turn ? flash : 0, 1);
        }|~|int turn = -(DAT_00338b44->server == i);
        {{j:int|~|unsigned}} j = 0;
        while (j < 3) {
            int n = 48 + i * 3 + j;
            ScoreSprite *&sprite = Sprite(self, n);
            sprite->SetTile(Def(n).tile + self->sets[i] + (j == 0 ? turn : 0));
            FUN_000ffb3c(self->sprite[n], false);
            FUN_000ee510(sprite, i, j, turn ? flash : 0, 1);
            j++;
        }
        turn = -(DAT_00338b44->receiver == i);
        int set = self->lastSetOnly ? self->count - 1 : 0;
        j = 0;
        while (j < 3) {
            int n = 54 + i * 3 + j;
            ScoreSprite *&sprite = Sprite(self, n);
            sprite->SetTile(Def(n).tile + self->resultGame[i][set] + (j == 0 ? turn : 0));
            FUN_000ffb3c(self->sprite[n], false);
            FUN_000ee510(sprite, i + 2, j, turn ? flash : 0, 1);
            j++;
        }}}
    }
    self->frame++;
}
