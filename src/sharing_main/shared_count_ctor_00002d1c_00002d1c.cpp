/* HSTMATCH module=hstp_trans_main.prx start=0x00002d1c end=0x00002d3c symbol=__ct__10C_00002c98Fv lang=c++ */
/* Clone of src/eboot/shared_count_ctor_00002d1c.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/string_runtime.h"

/* A new count: one use, one weak reference. */
C_00002c98::C_00002c98() : uses(1), weak(1)
{
}
