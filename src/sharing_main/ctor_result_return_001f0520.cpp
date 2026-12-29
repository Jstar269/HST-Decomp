/* HSTMATCH module=hstp_trans_main.prx start=0x001f0520 end=0x001f0600 symbol=FUN_001f0520 lang=c++ */
/* Clone of src/eboot/ctor_result_return_001e22cc.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/result_screen.h"

extern "C" char DAT_00393ea0;
extern "C" char DAT_00393b68;
extern "C" char DAT_002d8870;
extern "C" char DAT_002d89bc;
extern "C" char DAT_002d89e0;

extern "C" void FUN_00109a44(void *, void *, int);
extern "C" void FUN_00108e6c(void *, float);
extern "C" void FUN_001090f4(void *, int);
extern "C" void FUN_00225e94(void *, void *, void *, int);
extern "C" void FUN_00225f18(void *, void *, void *, int);
extern "C" void FUN_00225fb4(void *, void *, void *, int);
extern "C" void FUN_0022618c(void *, void *, void *);
extern "C" void FUN_00226820(void *, void *);

/* Build the return page: load its layout, attach the child objects and cache a value from the 0x22b8 object. */
extern "C" void FUN_001f0520(ResultScreen *self) {
    ResultObj *obj;
    FUN_00109a44(self->return_lay, &DAT_00393ea0, 0);
    FUN_00108e6c(self->return_lay, 2900.0f);
    FUN_001090f4(self->return_lay, -256);
    FUN_00225e94(self->unk21e8, self->return_lay, &DAT_00393b68, 1);
    FUN_00225f18(self->unk21ec, self->unk21e8, &DAT_002d8870, 10);
    FUN_00225fb4(self->unk22b4, self->unk21e8, &DAT_002d89bc, 1);
    FUN_0022618c(&self->unk22c0, self->unk21e8, &DAT_002d89e0);
    obj = self->unk22c0;
    obj->unkd8 = 0;
    obj->unk114 = 1;
    FUN_00226820(self->unk22c4, self->return_lay);
    self->unk2358 = (int)self->unk22b8->unk64;
}
