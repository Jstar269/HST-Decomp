/* HSTMATCH module=hstp_trans_main.prx start=0x000c618c end=0x000c6270 symbol=FUN_000c618c lang=c++ */
/* Clone of src/eboot/FUN_000c29bc.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/body_obj.h"

extern "C" void FUN_00022570(void *, void *, const Float4 *);

/* Set the two scalars, the integer and the vectors; the counter counts the first BODY_COUNTER_LIMIT calls. */
extern "C" void FUN_000c618c(float value1, float value2, BodyObj *self, const Float4 *firstArg,
                              const Float4 *secondArg, const int *valueArg)
{
    Float4 first = *firstArg;
    Float4 second = *secondArg;
    if (self->counter < BODY_COUNTER_LIMIT) {
        self->unk04 = 1;
        self->counter = self->counter + 1;
    }
    self->unk120 = value1;
    self->unk124 = value2;
    self->unk134 = *valueArg;
    self->vec30 = first;
    self->vec10 = self->vec30;
    FUN_00022570(&self->vec40, &self->block90, &second);
    self->unk128 = 0;
}
