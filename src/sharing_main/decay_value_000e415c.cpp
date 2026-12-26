/* HSTMATCH module=hstp_trans_main.prx start=0x000e415c end=0x000e4290 symbol=FUN_000e415c lang=c++ */
/* Clone of src/eboot/decay_value_000dff70.cpp (hstclone.py tag dsn45): addresses substituted; exact match verified; names and types await human review. */
/* One step of the fading value. */
#include "hst/decay_value.h"

extern "C" void FUN_000e415c(DecayValue *self)
{
    DecayStep(self);
}
