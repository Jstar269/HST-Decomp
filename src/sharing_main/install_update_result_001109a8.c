/* HSTMATCH module=hstp_trans_main.prx start=0x001109a8 end=0x00110a7c symbol=FUN_001109a8 lang=c99 helpers=FUN_00110268@0x00110268-0x00110294 */
/* Clone of src/eboot/install_update_result_0010abe8.c (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly, adapted from netconf_update_result_0010a7cc.c with the same-file logger placed by helpers=; exact match verified; names and types await human review. */
#include "hst/utility_dialog_objs.h"

extern char DAT_0037fec0;
extern char DAT_0037fd2c;
extern char DAT_0037ff04;
extern int FUN_00110a7c(GamedataInstallParams *);
extern int FUN_002c7a48(void);
extern int FUN_002c79c8(void);
static void FUN_00110268(...) {}

int FUN_001109a8(GamedataInstallParams *self, int *out)
{
    FUN_00110a7c(self);
    int r = FUN_002c7a48();
    if (r < 0)
        return r;
    switch (r) {
        case 3: {
            r = FUN_002c79c8();
            if (r < 0) {
                FUN_00110268(&DAT_0037fec0, r);
            }
            break;
        }
        case 0: {
            if (self->base.result < 0) {
                FUN_00110268(&DAT_0037fd2c, self->base.result);
                r = self->base.result;
                *out = -1;
            } else if (self->base.result == 0) {
                *out = 1;
            } else {
                FUN_00110268(&DAT_0037ff04, self->base.result);
                *out = -1;
            }
            break;
        }
    }
    return r;
}

