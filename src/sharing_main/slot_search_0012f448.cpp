/* HSTMATCH module=hstp_trans_main.prx start=0x0012f448 end=0x0012f5f0 symbol=FUN_0012f448 lang=c++ */
/* Reconstruction by an AI agent: port of slot_search_00124274.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/scan_slot.h"

extern int DAT_003e1e84;
extern int DAT_003e47d4;
extern int DAT_00381180;
extern int DAT_00381188;
extern ScanSlot DAT_003e48c4[];

extern "C" {
int FUN_000e23f4(int, int);
int FUN_001304d0(ScanHost *, int);
}

extern "C" void FUN_0012f448(ScanHost *self)
{
    if (FUN_000e23f4(DAT_003e1e84, -1) != 0) {
        self->flag = 0;
    }
    if (self->flag == 0) {
        for (int i = DAT_003e47d4 + 1; i <= 0xe0; i++) {
            ScanSlot *s = &DAT_003e48c4[i];
            if (i < 0) {
                continue;
            }
            if (i == 0xe0) {
                i = -1;
                continue;
            }
            if (s->type == 3 && s->count > 0) {
                int r = FUN_001304d0(self, i);
                if (r >= 0) {
                    DAT_003e47d4 = i;
                    DAT_00381188 = r;
                    break;
                }
            }
        }
    } else {
        for (int i = DAT_00381180 + 1; i <= 0xe0; i++) {
            ScanSlot *s = &DAT_003e48c4[i];
            if (i < 0) {
                continue;
            }
            if (i == 0xe0) {
                i = -1;
                continue;
            }
            if (s->type == 2 && s->count > 0) {
                int r = FUN_001304d0(self, i);
                if (r >= 0) {
                    DAT_00381180 = i;
                    DAT_00381188 = r;
                    break;
                }
            }
        }
    }
    if (DAT_00381188 >= 0) {
        self->result = DAT_00381188;
    }
}
