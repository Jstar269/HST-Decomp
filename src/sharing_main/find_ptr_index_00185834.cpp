/* HSTMATCH module=hstp_trans_main.prx start=0x00185834 end=0x00185884 symbol=FUN_00185834 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the list class of hst/table_page.h in place of a raw second read of the count; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off

#include "hst/table_page.h"

enum { INDEX_NONE = 0x7fffffff };

/* Index of the first entry of listA whose number is `id`, or INDEX_NONE. */
extern "C" unsigned FUN_00185834(TablePage *self, int id)
{
    unsigned i = 0;
    if (self->listA.size() != 0) {
        do {
            if (id == *self->listA[i])
                return i;
            i++;
        } while (i < self->listA.size());
    }
    return INDEX_NONE;
}
