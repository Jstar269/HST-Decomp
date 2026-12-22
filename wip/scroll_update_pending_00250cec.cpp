/* HSTMATCH module=EBOOT.BIN start=0x00250cec end=0x00250f48 symbol=FUN_00250cec lang=c++ */
/* MATCH-PENDING: global arena is independently declared in existing sources; reconcile its shared type and record bounds. */
#include "hst/scroll_list_obj.h"

extern unsigned char DAT_002fbef9;
extern unsigned char DAT_002fbefa;
extern int DAT_002fcbc8;
extern int DAT_002fcbcc;
struct RecordData {
    signed char records[2][16][6];
};
struct GlobalData {
    char unk00[0x86c10];
    RecordData data;
};
extern GlobalData *DAT_003415a8;
extern int DAT_0034a780;
extern int DAT_0034a784;

extern "C" {
void FUN_002ada80(int);
}

extern "C" void FUN_00250cec(ScrollListObj *self, int param_2)
{
    bool bVar1 = true;
    if (self->kind != 4 && self->kind != 6) {
        bVar1 = false;
    }
    if (bVar1) {
        self->unk300 = param_2;
        if (param_2 == 0) {
            DAT_0034a784 = 0;
            DAT_002fbefa = 1;
        } else {
            DAT_0034a784 = self->items[param_2]->id;
            DAT_002fbefa = 0;
        }
    } else {
        self->unk2fc = param_2;
        if (param_2 == 0) {
            DAT_0034a780 = 0;
            DAT_002fbef9 = 1;
        } else {
            DAT_0034a780 = self->items[param_2]->id;
            DAT_002fbef9 = 0;
        }

        int iVar5 = 0;
        do {
            int iVar4 = 0;
            do {
                RecordData *data = &DAT_003415a8->data;
                float fVar6 = (float)data->records[iVar4 != 0][param_2][iVar5];
                if (fVar6 >= 0.0f) {
                    FUN_002ada80((int)fVar6);
                }

                data = &DAT_003415a8->data;
                int local_4 = iVar5 - 1;
                const int *p1 = (DAT_002fcbc8 < local_4) ? &local_4 : &DAT_002fcbc8;
                fVar6 = (float)data->records[1][param_2][*p1];
                if (fVar6 >= 0.0f) {
                    FUN_002ada80((int)fVar6);
                }

                data = &DAT_003415a8->data;
                int local_8 = iVar5 - 1;
                const int *p2 = (DAT_002fcbcc < local_8) ? &local_8 : &DAT_002fcbcc;
                fVar6 = (float)data->records[0][param_2][*p2];
                if (fVar6 >= 0.0f) {
                    FUN_002ada80((int)fVar6);
                }
                ++iVar4;
            } while (iVar4 < 2);
            ++iVar5;
        } while (iVar5 < 5);
    }
}
// near miss from lane s10171846g1r1-0 (unreviewed)
// Byte-exact retry: shared ScrollListObj replaces the draft's duplicate
// owner. Explicit typed record-region addresses are acquired before each
// max-bound evaluation, yielding retail's address and load schedule.
// The global arena is already represented by Arena in
// src/eboot/arena_init_0018c704.c and SetupData in include/hst/slot_block.h;
// those declarations cannot be unified without changing existing files.
// The 2x16x6 record layout and bounds require corroboration.
// near miss from lane terraflex-20261205 (unreviewed)
