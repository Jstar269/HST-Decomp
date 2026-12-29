/* HSTMATCH module=hstp_trans_main.prx start=0x001d06dc end=0x001d07f4 symbol=FUN_001d06dc lang=c99 rodata=0x002d6888 */
/* Clone of src/eboot/state_dispatch_001c2498.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/menu_state.h"

extern void FUN_001dbf18(void *self);
extern void FUN_001d0b9c(void *self);
extern void FUN_001d0ba4(void *self);
extern void FUN_001d0e1c(void *self);
extern void FUN_001d1050(void *self);
extern void FUN_001d11c8(void *self);
extern void FUN_001d1234(void *self);
extern void FUN_001d131c(void *self);
extern void FUN_001d1444(void *self);
extern void FUN_001d160c(void *self);
extern void FUN_001d18b8(void *self);
extern void FUN_001d1978(void *self);
extern void FUN_001d19d8(void *self);
extern void FUN_001d1a64(void *self);

/* Per-frame update: base update, then the handler for the current state (ids 0..12). */
void FUN_001d06dc(MenuState *self)
{
    FUN_001dbf18(self);
    switch (self->state) {
    case 0: FUN_001d0b9c(self); break;
    case 1: FUN_001d0ba4(self); break;
    case 2: FUN_001d0e1c(self); break;
    case 3: FUN_001d1050(self); break;
    case 4: FUN_001d11c8(self); break;
    case 5: FUN_001d1234(self); break;
    case 6: FUN_001d131c(self); break;
    case 7: FUN_001d1444(self); break;
    case 8: FUN_001d160c(self); break;
    case 9: FUN_001d18b8(self); break;
    case 10: FUN_001d1978(self); break;
    case 11: FUN_001d19d8(self); break;
    case 12: FUN_001d1a64(self); break;
    }
}
