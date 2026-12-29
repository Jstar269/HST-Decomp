/* HSTMATCH module=hstp_trans_main.prx start=0x000d9638 end=0x000d9774 symbol=FUN_000d9638 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/string_copy_ctor_000d5948.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the string and the vector have the shared types of hst/short_string.h and hst/plain_vector.h, and the count comes from the library's distance(); exact match verified; names and types await human review. MATCH-PENDING matching idiom: PointerDistance() of hst/plain_vector.h returns long, unlike the difference in AddSize(), so that the count is computed twice. */
#include "hst/plain_vector.h"
#include "hst/short_string.h"

/* A string with the vector of numbers that follows it. */
struct NumberedText {
    ShortString text;         /* 0x00 */
    PlainVector<int> numbers; /* 0x0c */
};

extern "C" void FUN_000c7cb8(PlainVector<int> *self, unsigned count, ReserveTag);

/* Copies [first, last) into an empty vector (the function 0xd8ff4). */
static inline void InitRange(PlainVector<int> *self, int *first, int *last)
{
    unsigned count = PointerDistance(first, last);
    if (count != 0) {
        FUN_000c7cb8(self, count, ReserveTag());
        CopyElements(first, last, self->end());
        self->AddSize(first, last);
    }
}

/* Copy constructor. */
extern "C" NumberedText *FUN_000d9638(NumberedText *self, const NumberedText *other)
{
    CopyString(&self->text, &other->text);
    PlainVector<int> *numbers = &self->numbers;
    numbers->data = 0;
    numbers->size = 0;
    numbers->capacity = 0;
    InitRange(numbers, other->numbers.data, other->numbers.data + other->numbers.size);
    return self;
}
