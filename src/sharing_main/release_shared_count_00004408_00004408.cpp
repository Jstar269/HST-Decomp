/* HSTMATCH module=hstp_trans_main.prx start=0x00004408 end=0x0000449c symbol=FUN_00004408 lang=c++ */
/* Clone of src/eboot/release_shared_count_00004408.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/string_runtime.h"

/* Drops one reference: the last use disposes of the object, the last weak reference deletes the count itself. */
extern "C" void FUN_00004408(C_00002c98 *self) throw()
{
    if (--self->uses == 0) {
        self->vf10();
    }
    if (--self->weak == 0) {
        delete self;
    }
}
