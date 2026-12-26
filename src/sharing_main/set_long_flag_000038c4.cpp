/* HSTMATCH module=hstp_trans_main.prx start=0x000038c4 end=0x00003900 symbol=FUN_000038c4 lang=c++ */
/* Reconstruction by an AI agent: port of set_long_flag_000038c4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Library string: note whether the text is in a block of its own. */
struct CharAllocator {
    typedef unsigned size_type;
};

/* A bit field of a type that depends on a template argument is read and written as a whole word. */
template <class CharT, class Allocator> struct LongText {
    typedef typename Allocator::size_type size_type;
    size_type isLong : 1;
    size_type capacity : 31;
    size_type length;
    CharT *data;
};

extern "C" LongText<char, CharAllocator> *FUN_00003004(void *self);

extern "C" void FUN_000038c4(void *self, bool isLong)
{
    FUN_00003004(self)->isLong = isLong;
}
