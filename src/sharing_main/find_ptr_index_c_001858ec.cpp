/* HSTMATCH module=hstp_trans_main.prx start=0x001858ec end=0x0018593c symbol=FUN_001858ec lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the list class of hst/table_page.h in place of a raw second read of the count; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off

#include "hst/table_page.h"

enum { INDEX_NONE = 0x7fffffff };

/* Index of the first entry of listC whose number is `id`, or INDEX_NONE. */
extern "C" unsigned FUN_001858ec(TablePage *self, int id)
{
    unsigned i = 0;
    if (self->listC.size() != 0) {
        do {
            if (id == *self->listC[i])
                return i;
            i++;
        } while (i < self->listC.size());
    }
    return INDEX_NONE;
}
