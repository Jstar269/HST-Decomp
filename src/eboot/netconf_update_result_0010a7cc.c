/* HSTMATCH module=EBOOT.BIN start=0x0010a7cc end=0x0010a8a0 symbol=FUN_0010a7cc lang=c99 helpers=FUN_0010a4a8@0x0010a4a8-0x0010a4d4 */
/* Reconstruction by an AI agent from the disassembly, with the same-file logger placed by helpers=; exact match verified; names and types await human review. */
#include "hst/utility_dialog_objs.h"

extern char DAT_002d8f1c;
extern char DAT_002d8f58;
extern char DAT_002d8f74;
extern int FUN_0010a8a0(NetconfObj *);
extern int FUN_002b7c58(void);
extern int FUN_002b7ce0(void);
static void FUN_0010a4a8(...) {}

int FUN_0010a7cc(NetconfObj *self, int *out)
{
    FUN_0010a8a0(self);
    int r = FUN_002b7c58();
    if (r < 0)
        return r;
    switch (r) {
        case 3: {
            r = FUN_002b7ce0();
            if (r < 0) {
                FUN_0010a4a8(&DAT_002d8f1c, r);
            }
            break;
        }
        case 0: {
            if (self->cfg.base.result < 0) {
                FUN_0010a4a8(&DAT_002d8f58, self->cfg.base.result);
                r = self->cfg.base.result;
                *out = -1;
            } else if (self->cfg.base.result == 0) {
                *out = 1;
            } else {
                FUN_0010a4a8(&DAT_002d8f74, self->cfg.base.result);
                *out = -1;
            }
            break;
        }
    }
    return r;
}

