/* HSTMATCH module=EBOOT.BIN start=0x0010abe8 end=0x0010acbc symbol=FUN_0010abe8 lang=c99 helpers=FUN_0010a4a8@0x0010a4a8-0x0010a4d4 */
/* Reconstruction by an AI agent from the disassembly, adapted from netconf_update_result_0010a7cc.c with the same-file logger placed by helpers=; exact match verified; names and types await human review. */
#include "hst/utility_dialog_objs.h"

extern char DAT_002d90ec;
extern char DAT_002d8f58;
extern char DAT_002d9130;
extern int FUN_0010acbc(GamedataInstallParams *);
extern int FUN_002b7ca8(void);
extern int FUN_002b7c28(void);
static void FUN_0010a4a8(...) {}

int FUN_0010abe8(GamedataInstallParams *self, int *out)
{
    FUN_0010acbc(self);
    int r = FUN_002b7ca8();
    if (r < 0)
        return r;
    switch (r) {
        case 3: {
            r = FUN_002b7c28();
            if (r < 0) {
                FUN_0010a4a8(&DAT_002d90ec, r);
            }
            break;
        }
        case 0: {
            if (self->base.result < 0) {
                FUN_0010a4a8(&DAT_002d8f58, self->base.result);
                r = self->base.result;
                *out = -1;
            } else if (self->base.result == 0) {
                *out = 1;
            } else {
                FUN_0010a4a8(&DAT_002d9130, self->base.result);
                *out = -1;
            }
            break;
        }
    }
    return r;
}

