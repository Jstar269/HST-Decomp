/* HSTMATCH module=hstp_trans_main.prx start=0x001516e4 end=0x00151764 symbol=FUN_001516e4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): list of stands with the class of hst/ground_load.h in place of a volatile count; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off

#include "hst/ground_load.h"

extern "C" int DAT_003e9600;

/* The stand with number `id`, or an empty one with number -1. */
extern "C" GroundSeat *FUN_001516e4(Ground *self, int id)
{
    int found = -1;
    unsigned i = 0;
    if (self->seats.Size() != 0) {
        do {
            if (id == self->seats[i].id) {
                found = i;
                break;
            }
            i++;
        } while (i < self->seats.Size());
    }
    if (found < 0) {
        DAT_003e9600 = -1;
        return (GroundSeat *)&DAT_003e9600;
    }
    return &self->seats[found];
}
