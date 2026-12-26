/* HSTMATCH module=EBOOT.BIN start=0x001c2498 end=0x001c25b0 symbol=FUN_001c2498 lang=c99 rodata=0x002c6378 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/menu_state.h"

extern void FUN_001cd83c(void *self);
extern void FUN_001c2874(void *self);
extern void FUN_001c287c(void *self);
extern void FUN_001c2ac0(void *self);
extern void FUN_001c2cc4(void *self);
extern void FUN_001c2e3c(void *self);
extern void FUN_001c2ea8(void *self);
extern void FUN_001c2f90(void *self);
extern void FUN_001c30b8(void *self);
extern void FUN_001c3280(void *self);
extern void FUN_001c352c(void *self);
extern void FUN_001c35ec(void *self);
extern void FUN_001c364c(void *self);
extern void FUN_001c36d8(void *self);

/* Per-frame update: base update, then the handler for the current state (ids 0..12). */
void FUN_001c2498(MenuState *self)
{
    FUN_001cd83c(self);
    switch (self->state) {
    case 0: FUN_001c2874(self); break;
    case 1: FUN_001c287c(self); break;
    case 2: FUN_001c2ac0(self); break;
    case 3: FUN_001c2cc4(self); break;
    case 4: FUN_001c2e3c(self); break;
    case 5: FUN_001c2ea8(self); break;
    case 6: FUN_001c2f90(self); break;
    case 7: FUN_001c30b8(self); break;
    case 8: FUN_001c3280(self); break;
    case 9: FUN_001c352c(self); break;
    case 10: FUN_001c35ec(self); break;
    case 11: FUN_001c364c(self); break;
    case 12: FUN_001c36d8(self); break;
    }
}
