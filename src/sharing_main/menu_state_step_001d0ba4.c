/* HSTMATCH module=hstp_trans_main.prx start=0x001d0ba4 end=0x001d0e1c symbol=FUN_001d0ba4 lang=c99 rodata=0x002d68bc */
/* Reconstruction by an AI agent: port of menu_state_step_001c287c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_00391f58[];
extern const char DAT_00391ff4[];
extern const char DAT_00391fac[];
extern void FUN_001d0468(const char *, ...);
#include "hst/menu_state.h"

extern int DAT_003f3610;
extern int DAT_003ea914;
extern char DAT_003eaad8;
extern int FUN_0022a100(StateSrc *);
extern int FUN_001d5580(void);
extern int FUN_002bf5d0(void *, int);
extern void FUN_001dbf68(MenuState *, int, int);
extern void FUN_001d06dc(MenuState *);
extern void FUN_0023530c(int);
extern void FUN_001d823c(void *);
extern void FUN_001d82e0(void *);
extern void FUN_001d82f0(void *);
extern void FUN_001d8300(void *);
extern void FUN_001d8ebc(void *);
extern void FUN_001d8ec4(void *);
extern void FUN_0019cdc8(int, int);
extern void FUN_001dbab4(void *);
extern void FUN_001c28a4(float, void *);
extern void FUN_001c04c4(void *);

/* State handler: reads the chosen action id from the source object (0 confirm, 1-6 and 9 pick an entry,
   7 and 8 ignored) and starts the matching flow. */
void FUN_001d0ba4(MenuState *self)
{
    int action;
    int result;

    if (!(self->src)) { FUN_001d0468(DAT_00391f58, DAT_00391ff4, DAT_00391fac, 1374); for (;;) {} }
    action = FUN_0022a100(self->src);
    switch (action) {
    case 0:
        result = FUN_001d5580();
        if (result != 0) {
            result = FUN_002bf5d0(self->parent, 0);
            if (result != 0) {
                FUN_001dbf68(self, 5, 1);
                FUN_001d06dc(self);
                FUN_0023530c(DAT_003f3610);
            }
        }
        break;
    case 1:
        FUN_001dbf68(self, 0, 1);
        FUN_001d823c(self->parent);
        break;
    case 2:
        FUN_001dbf68(self, 0, 1);
        FUN_001d82e0(self->parent);
        break;
    case 3:
        FUN_001dbf68(self, 0, 1);
        FUN_001d82f0(self->parent);
        break;
    case 4:
        FUN_001dbf68(self, 0, 1);
        FUN_001d8300(self->parent);
        break;
    case 9:
        FUN_001d8ebc(self->parent);
        self->unke8 = 0;
        self->unkf0 = 0;
        FUN_0019cdc8(DAT_003ea914, 3);
        FUN_001dbf68(self, 8, 1);
        FUN_001dbab4(self->parent);
        break;
    case 5:
        FUN_001d8ebc(self->parent);
        self->unke8 = 2;
        self->unkf0 = 0;
        FUN_0019cdc8(DAT_003ea914, 3);
        FUN_001dbf68(self, 8, 1);
        FUN_001dbab4(self->parent);
        break;
    case 6:
        FUN_001d8ec4(self->parent);
        self->unke8 = 1;
        self->unkf0 = 0;
        FUN_0019cdc8(DAT_003ea914, 3);
        FUN_001dbf68(self, 8, 1);
        FUN_001dbab4(self->parent);
        break;
    case 7:
    case 8:
        break;
    default:
        break;
    }
    result = self->unk10;
    if (result == 0) {
        FUN_001c28a4(0.1f, &DAT_003eaad8);
        FUN_001c04c4(&DAT_003eaad8);
    }
    if (self->src->state == 0xb && self->unk10 != 8) {
        FUN_001dbf68(self, 0, 1);
    }
}
