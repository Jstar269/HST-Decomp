/* HSTMATCH module=hstp_trans_main.prx start=0x00003370 end=0x0000371c symbol=FUN_00003370 lang=c++ data=0x00374690 */
/* Reconstruction by an AI agent: port of string_replace_range_00003370.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Library string: put the characters [first, last) in place of n characters at pos. The new text goes into a larger
   block when it does not fit; a source range inside the part that moves is copied away first. */
#include "hst/string_runtime.h"

namespace std {
class exception { public: exception(); virtual ~exception(); };
class logic_error : public exception { public: logic_error(const char *); virtual ~logic_error(); private: int pad[2]; };
class length_error : public logic_error { public: length_error(const char *); virtual ~length_error(); };
class out_of_range : public logic_error { public: out_of_range(const char *); virtual ~out_of_range(); };
}

struct String;

extern "C" {
extern const char DAT_0037468c;     /* the terminator of a new block */
extern const char DAT_0037468d;     /* the terminator of a text changed in place */

bool FUN_000030d0(const String *);                  /* is the text in a block of its own */
char *FUN_000031d0(String *);                       /* the text inside the object */
unsigned char FUN_00003168(const String *);         /* its length */
char *&FUN_000031b0(String *);                      /* the block */
unsigned &FUN_00003190(String *);                   /* the length of the text in the block */
unsigned FUN_00003c50(const String *);              /* the size of the block */
unsigned FUN_00003b30(const String *);              /* the longest text */
const unsigned &FUN_00003ba4(const unsigned &, const unsigned &); /* the smaller one */
unsigned FUN_00003b80(const char *first, const char *last);       /* their distance */
unsigned FUN_000039b8(unsigned size);               /* round up to a block size */
void *FUN_00003994(String *);                       /* the allocator */
char *FUN_00003978(void *allocator, unsigned size, const void *hint);
void FUN_00003900(void *allocator, char *block, unsigned size);
char *FUN_00002f68(char *to, const char *from, unsigned n);
char *FUN_0000375c(char *to, const char *from, unsigned n);
char *FUN_0000391c(const char *first, const char *last, char *to);
void FUN_00002f84(char &to, const char &from);
void FUN_000038c4(String *, bool isLong);
void FUN_00003880(String *, unsigned capacity);
void FUN_0000371c(String *, unsigned length);
void *FUN_000037f8(String *, const void *allocator);
void FUN_0000435c(String *, const char *first, const char *last, int hint);
void FUN_00003778(String *, const char **text, unsigned *length);
String *FUN_00004138(String *, int);
}

struct String {
    unsigned words[3];

    String(const void *allocator) { FUN_000037f8(this, allocator); }
    ~String() { FUN_00004138(this, -1); }
};

enum { SHORT_CAPACITY = 11 };

extern "C" String *FUN_00003370(String *self, unsigned pos, unsigned n, const char *first, const char *last, EmptyTag)
{
    unsigned size;
    unsigned capacity;
    char *data;
    bool isLong = FUN_000030d0(self);
    if (!isLong) {
        data = FUN_000031d0(self);
        size = FUN_00003168(self);
        capacity = SHORT_CAPACITY;
    } else {
        data = FUN_000031b0(self);
        size = FUN_00003190(self);
        capacity = FUN_00003c50(self);
    }
    if (pos > size)
        throw std::out_of_range("basic_string: out_of_range");
    unsigned removed = FUN_00003ba4(n, size - pos);
    unsigned added = FUN_00003b80(first, last);
    unsigned longest = FUN_00003b30(self);
    if (added > longest || size - removed > longest - added)
        throw std::length_error("basic_string: length_error");
    unsigned newSize = size - removed + added;
    unsigned tail = size - (pos + removed);
    if (newSize >= capacity) {
        unsigned newCapacity = FUN_000039b8(capacity);
        while (newCapacity < newSize + 1)
            newCapacity = FUN_000039b8(newCapacity * 2);
        char *block = FUN_00003978(FUN_00003994(self), newCapacity, 0);
        if (pos != 0)
            FUN_00002f68(block, data, pos);
        FUN_0000391c(first, last, block + pos);
        if (tail != 0)
            FUN_00002f68(block + pos + added, data + pos + removed, tail);
        FUN_00002f84(block[newSize], DAT_0037468c);
        if (isLong)
            FUN_00003900(FUN_00003994(self), data, capacity);
        else
            FUN_000038c4(self, true);
        FUN_000031b0(self) = block;
        FUN_00003190(self) = newSize;
        FUN_00003880(self, newCapacity);
    } else {
        String copy(FUN_00003994(self));
        if (tail != 0 && data + pos + added < last && last <= data + size) {
            unsigned length;
            FUN_0000435c(&copy, first, last, 0);
            FUN_00003778(&copy, &first, &length);
        }
        if (tail != 0)
            FUN_0000375c(data + pos + added, data + pos + removed, tail);
        FUN_0000375c(data + pos, first, added);
        FUN_00002f84(data[newSize], DAT_0037468d);
        if (!isLong)
            FUN_0000371c(self, newSize);
        else
            FUN_00003190(self) = newSize;
    }
    return self;
}
