/* HSTMATCH module=hstp_trans_main.prx start=0x001f0814 end=0x001f08bc symbol=FUN_001f0814 lang=c99 data=0x00393f64 */
/* Clone of src/eboot/subobject_init_001e25c0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x393f64-0x002ec07c) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/result_screen.h"

extern void FUN_00109a44(void *a0, void *a1, int a2);
extern void FUN_00108e6c(void *a0, float f12);
extern void FUN_001090f4(void *a0, int a1);
extern void FUN_00225e94(void *a0, void *a1, void *a2, int a3);
extern void FUN_00225f18(void *a0, void *a1, void *a2, int a3);
extern void FUN_00108f54(void *a0, int a1);
extern void FUN_00226820(void *a0, void *a1);
extern void FUN_002266bc(void *a0, void *a1);

extern char DAT_00393bbc[];
extern char DAT_002d8c20[];

void FUN_001f0814(ResultScreen *self)
{
    FUN_00109a44(self->overlay_lay, "data/menu/result/result_main/result_overlay.lay", 0);
    FUN_00108e6c(self->overlay_lay, 3100.0f);
    FUN_001090f4(self->overlay_lay, -1);
    FUN_00225e94(self->unk25bc, self->overlay_lay, DAT_00393bbc, 5);
    FUN_00225f18(self->unk25d0, self->unk25bc, DAT_002d8c20, 0x17);
    FUN_00108f54(self->overlay_lay, 1);
    FUN_00226820(self->unk279c, self->overlay_lay);
    FUN_002266bc(self->unk2828, self->unk25f8);
}
