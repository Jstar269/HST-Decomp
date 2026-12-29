/* HSTMATCH module=EBOOT.BIN start=0x00236750 end=0x00236808 symbol=FUN_00236750 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the vector has the shared type of hst/plain_vector.h; the count comes from the library's distance(), and the size grows by the range that was copied; exact match verified; names and types await human review. MATCH-PENDING matching idiom: PointerDistance() of hst/plain_vector.h returns long, unlike the difference in AddSize(), so that the count is computed twice. */
/* Range initialisation of a vector of 2-byte elements: copies [first, last) into an empty vector. */
#include "hst/plain_vector.h"

/* Empty argument that tells this overload from the one for two numbers. */
struct RangeTag {};

extern "C" void FUN_00237444(PlainVector<short> *self, unsigned count, ReserveTag);

extern "C" void FUN_00236750(PlainVector<short> *self, short *first, short *last, RangeTag)
{
    unsigned count = PointerDistance(first, last);
    if (count != 0) {
        FUN_00237444(self, count, ReserveTag());
        CopyElements(first, last, self->end());
        self->AddSize(first, last);
    }
}
