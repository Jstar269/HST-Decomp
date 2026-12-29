/* HSTMATCH module=hstp_trans_main.prx start=0x0018589c end=0x001858ec symbol=FUN_0018589c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the list class of hst/table_page.h in place of a raw second read of the count; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off

#include "hst/table_page.h"

enum { INDEX_NONE = 0x7fffffff };

/* Index of the first entry of listB whose number is `id`, or INDEX_NONE. */
extern "C" unsigned FUN_0018589c(TablePage *self, int id)
{
    unsigned i = 0;
    if (self->listB.size() != 0) {
        do {
            if (id == *self->listB[i])
                return i;
            i++;
        } while (i < self->listB.size());
    }
    return INDEX_NONE;
}
