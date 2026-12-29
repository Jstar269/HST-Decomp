/* HSTMATCH module=hstp_trans_main.prx start=0x001f0600 end=0x001f06e0 symbol=FUN_001f0600 lang=c++ */
/* Clone of src/eboot/ctor_result_exhibition_001e23ac.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/result_screen.h"

extern "C" char DAT_00393ed4;
extern "C" char DAT_00393b74;
extern "C" char DAT_002d8a04;
extern "C" char DAT_002d8b90;
extern "C" char DAT_002d8bb4;

extern "C" void FUN_00109a44(void *, void *, int);
extern "C" void FUN_00108e6c(void *, float);
extern "C" void FUN_001090f4(void *, int);
extern "C" void FUN_00225e94(void *, void *, void *, int);
extern "C" void FUN_00225f18(void *, void *, void *, int);
extern "C" void FUN_00225fb4(void *, void *, void *, int);
extern "C" void FUN_0022618c(void *, void *, void *);
extern "C" void FUN_00226820(void *, void *);

/* Build the exhibition page: load its layout, attach the child objects and cache a value from the 0x2458 object. */
extern "C" void FUN_001f0600(ResultScreen *self) {
    ResultObj *obj;
    FUN_00109a44(self->exhibition_lay, &DAT_00393ed4, 0);
    FUN_00108e6c(self->exhibition_lay, 2900.0f);
    FUN_001090f4(self->exhibition_lay, -256);
    FUN_00225e94(self->unk2360, self->exhibition_lay, &DAT_00393b74, 1);
    FUN_00225f18(self->unk2364, self->unk2360, &DAT_002d8a04, 12);
    FUN_00225fb4(self->unk2454, self->unk2360, &DAT_002d8b90, 1);
    FUN_0022618c(&self->unk2460, self->unk2360, &DAT_002d8bb4);
    obj = self->unk2460;
    obj->unkd8 = 0;
    obj->unk114 = 1;
    FUN_00226820(self->unk22c4, self->exhibition_lay);
    self->unk2358 = (int)self->unk2458->unk64;
}
