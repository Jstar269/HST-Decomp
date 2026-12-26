/* HSTMATCH module=hstp_trans_main.prx start=0x0011058c end=0x00110660 symbol=FUN_0011058c lang=c99 helpers=FUN_00110268@0x00110268-0x00110294 */
/* Clone of src/eboot/netconf_update_result_0010a7cc.c (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly, with the same-file logger placed by helpers=; exact match verified; names and types await human review. */
#include "hst/utility_dialog_objs.h"

extern char DAT_0037fcf0;
extern char DAT_0037fd2c;
extern char DAT_0037fd48;
extern int FUN_00110660(NetconfObj *);
extern int FUN_002c79f8(void);
extern int FUN_002c7a80(void);
static void FUN_00110268(...) {}

int FUN_0011058c(NetconfObj *self, int *out)
{
    FUN_00110660(self);
    int r = FUN_002c79f8();
    if (r < 0)
        return r;
    switch (r) {
        case 3: {
            r = FUN_002c7a80();
            if (r < 0) {
                FUN_00110268(&DAT_0037fcf0, r);
            }
            break;
        }
        case 0: {
            if (self->cfg.base.result < 0) {
                FUN_00110268(&DAT_0037fd2c, self->cfg.base.result);
                r = self->cfg.base.result;
                *out = -1;
            } else if (self->cfg.base.result == 0) {
                *out = 1;
            } else {
                FUN_00110268(&DAT_0037fd48, self->cfg.base.result);
                *out = -1;
            }
            break;
        }
    }
    return r;
}

