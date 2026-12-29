/* HSTMATCH module=EBOOT.BIN start=0x001a673c end=0x001a680c symbol=FUN_001a673c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the vector has the shared type of hst/plain_vector.h; the count comes from the library's distance(), and the size grows by the range that was copied; exact match verified; names and types await human review. MATCH-PENDING matching idiom: PointerDistance() of hst/plain_vector.h returns long, unlike the difference in AddSize(), so that the count is computed twice. */
/* Copy constructor of a vector of numbers. */
#include "hst/plain_vector.h"

extern "C" void FUN_001a864c(PlainVector<int> *self, unsigned count, ReserveTag);

extern "C" PlainVector<int> *FUN_001a673c(PlainVector<int> *self, const PlainVector<int> *other)
{
    self->data = 0;
    self->size = 0;
    self->capacity = 0;
    int *first = other->data;
    int *last = first + other->size;
    unsigned count = PointerDistance(first, last);
    if (count != 0) {
        FUN_001a864c(self, count, ReserveTag());
        CopyElements(first, last, self->end());
        self->AddSize(first, last);
    }
    return self;
}
