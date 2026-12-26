/* HSTMATCH module=EBOOT.BIN start=0x0025ccfc end=0x0025cf20 symbol=FUN_0025ccfc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Puts the line view into one of its four modes: help text, hidden, confirm text, end. */
#include "hst/text_bank_lookup.h"

struct Room {
    char pad[0x2c02];
    unsigned char asked; /* 0x2c02 */
};
struct LineView {
    char pad00[0x5c];
    Room *room;    /* 0x5c */
    int mode;      /* 0x60 */
    int step;      /* 0x64 */
};
struct HelpBar;
struct Session;
extern "C" {
extern Session *DAT_00338ac4;
extern int DAT_0034179c; /* sound player */
extern HelpBar *DAT_003415ac;
TextBank *FUN_0018c9f4(int bank);
void FUN_000baa34(Session *session, int state);
void FUN_00103628(void *widget, int hidden);
void FUN_00114168(HelpBar *bar, int kind, const char *text, int a, int b);
void FUN_00114178(HelpBar *bar, int kind, const char *text, int flags);
void FUN_001b1c44(int *player, int sound);
void FUN_0025cf20(LineView *self);
void FUN_0025d580(LineView *self);
}
extern "C" void FUN_0025ccfc(LineView *self, int mode)
{
    self->mode = mode;
    switch (mode) {
    case 0:
        FUN_00114178(DAT_003415ac, 3, TextGet(FUN_0018c9f4(TEXT_BANK_MESSAGES), 16, 0), 8);
        FUN_0025d580(self);
        break;
    case 1:
        FUN_00103628(DAT_003415ac, 1);
        FUN_00103628(self, 0);
        FUN_0025cf20(self);
        break;
    case 2:
        FUN_001b1c44(&DAT_0034179c, 3);
        self->room->asked = 1;
        FUN_00114168(DAT_003415ac, 0, TextGet(FUN_0018c9f4(TEXT_BANK_MESSAGES), 16, 1), 0, 0);
        FUN_0025d580(self);
        self->step = 0;
        break;
    case 3:
        FUN_00114168(DAT_003415ac, 2, TextGet(FUN_0018c9f4(TEXT_BANK_MESSAGES), 16, 6), 0, 0);
        FUN_0025d580(self);
        FUN_000baa34(DAT_00338ac4, 5);
        break;
    }
}
