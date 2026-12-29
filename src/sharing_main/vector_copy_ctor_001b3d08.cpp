/* HSTMATCH module=hstp_trans_main.prx start=0x001b3d08 end=0x001b3dd8 symbol=FUN_001b3d08 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/vector_copy_ctor_001a673c.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the vector has the shared type of hst/plain_vector.h; the count comes from the library's distance(), and the size grows by the range that was copied; exact match verified; names and types await human review. MATCH-PENDING matching idiom: PointerDistance() of hst/plain_vector.h returns long, unlike the difference in AddSize(), so that the count is computed twice. */
/* Copy constructor of a vector of numbers. */
#include "hst/plain_vector.h"

extern "C" void FUN_001b5c18(PlainVector<int> *self, unsigned count, ReserveTag);

extern "C" PlainVector<int> *FUN_001b3d08(PlainVector<int> *self, const PlainVector<int> *other)
{
    self->data = 0;
    self->size = 0;
    self->capacity = 0;
    int *first = other->data;
    int *last = first + other->size;
    unsigned count = PointerDistance(first, last);
    if (count != 0) {
        FUN_001b5c18(self, count, ReserveTag());
        CopyElements(first, last, self->end());
        self->AddSize(first, last);
    }
    return self;
}
