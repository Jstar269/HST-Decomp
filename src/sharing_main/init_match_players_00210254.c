/* HSTMATCH module=hstp_trans_main.prx start=0x00210254 end=0x002104c4 symbol=FUN_00210254 lang=c99 data=0x00397224 */
/* Clone of src/eboot/init_match_players_00201a84.c (hstclone.py tag c162207): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the match rotation in degrees and shared player fields; exact match verified; names and types await human review. Data: its string literals (2 strings, 0x00397224-0x00397237) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/match_players.h"

#include "hst/game.h"

extern MatchRotation *FUN_0020b940(void);
extern float FUN_000957bc(Player *);
extern float FUN_00066bb0(void *, char *, int);
extern float FUN_001a22b4(float, float, int);
extern void FUN_000953a8(Player *, float);
extern void FUN_000938e0(Player *, int);
extern void FUN_0013671c(float, Player *, int, int);
extern void FUN_0019fb6c(void *, void *, void *);
extern Game *DAT_003f3474;

void FUN_00210254(MatchPlayers *self, unsigned char kind, Player *a, Player *b)
{
    Player *p1;
    Player *p2;
    void *base;
    int x;
    int y;

    self->kind = kind;
    self->count = 0;
    MatchRotation *r = FUN_0020b940();
    float f = r->angleDeg * 0.017453292f;
    self->unk10 = 0;
    self->angleRad = f;
    self->unk18 = 0;
    self->unk1c = 0;
    self->p1 = a;
    self->p2 = b;
    if (self->p1 != 0) {
        self->count++;
    }
    if (self->p2 != 0) {
        self->count++;
    }
    x = 0;
    y = 0;
    FUN_0019fb6c(&x, &y, DAT_003f3474->unk58);
    p1 = self->p1;
    base = DAT_003f3474->unk12c4;
    if (p1 != 0) {
        self->saved20[0] = p1->sub ? p1->sub->unkf0 : -1;
        self->saved28[0] = self->p1->sub ? self->p1->sub->unkf8 : 0;
        self->saved2c[0] = FUN_000957bc(self->p1);
        self->saved34[0] = self->p1->sub ? self->p1->sub->unk104 : 0.0f;
        self->saved3c[0] = p1->unk32d;
        FUN_0013671c(-1.0f, p1, 0, 1);
        FUN_000953a8(self->p1, FUN_001a22b4(FUN_00066bb0(base, "BaseTall", 1),
                                  FUN_00066bb0(base, "Rating", 1), x));
        FUN_000938e0(p1, -1);
    }
    p2 = self->p2;
    if (p2 != 0) {
        self->saved20[1] = p2->sub ? p2->sub->unkf0 : -1;
        self->saved28[1] = self->p2->sub ? self->p2->sub->unkf8 : 0;
        self->saved2c[1] = FUN_000957bc(self->p2);
        self->saved34[1] = self->p2->sub ? self->p2->sub->unk104 : 0.0f;
        self->saved3c[1] = p2->unk32d;
        FUN_0013671c(-1.0f, p2, 0, 1);
        FUN_000953a8(self->p2, FUN_001a22b4(FUN_00066bb0(base, "BaseTall", 1),
                                  FUN_00066bb0(base, "Rating", 1), y));
        FUN_000938e0(p2, -1);
    }
}
