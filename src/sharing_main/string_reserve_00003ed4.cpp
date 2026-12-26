/* HSTMATCH module=hstp_trans_main.prx start=0x00003ed4 end=0x0000411c symbol=FUN_00003ed4 lang=c++ data=0x003746e4 */
/* Twin of src/eboot/string_reserve_00003ed4.cpp with the Sharing module's data addresses (lane p3, Claude Sonnet 5.6); exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (lane p3, Claude Sonnet 5.6) from the disassembly, after the style of src/eboot/string_replace_range_00003370.cpp and the shape of the standard library's basic_string::reserve; exact match verified; names and types await human review. */
/* Library string: makes room for `wanted` characters, moving the text between the object and a block of its own. */
#include "hst/string_runtime.h"

namespace std {
class exception { public: exception(); virtual ~exception(); };
class logic_error : public exception { public: logic_error(const char *); virtual ~logic_error(); private: int pad[2]; };
class length_error : public logic_error { public: length_error(const char *); virtual ~length_error(); };
}

struct String;

extern "C" {
extern const char DAT_00374754[];          /* "basic_string::reserve length_error" */
bool FUN_000030d0(const String *);                  /* is the text in a block of its own */
char *FUN_000031d0(String *);                       /* the text inside the object */
unsigned char FUN_00003168(const String *);         /* its length */
char *&FUN_000031b0(String *);                      /* the block */
unsigned &FUN_00003190(String *);                   /* the length of the text in the block */
unsigned FUN_00003c50(const String *);              /* the size of the block */
unsigned FUN_00003b30(const String *);              /* the longest text */
unsigned FUN_000039b8(unsigned size);               /* round up to a block size */
void *FUN_00003994(String *);                       /* the allocator */
char *FUN_00003978(void *allocator, unsigned size, const void *hint);
void FUN_00003900(void *allocator, char *block, unsigned size);
char *FUN_0000411c(const char *first, const char *last, char *to);   /* copy */
void FUN_000038c4(String *, bool isLong);
void FUN_00003880(String *, unsigned capacity);
void FUN_0000371c(String *, unsigned length);
}

struct String {
    unsigned words[3];
};

enum { SHORT_CAPACITY = 11 };

extern "C" void FUN_00003ed4(String *self, unsigned long wanted)
{
    if (wanted > FUN_00003b30(self))
        throw std::length_error(DAT_00374754);

    unsigned size;
    unsigned capacity;
    bool isLong = FUN_000030d0(self);
    if (!isLong) {
        size = FUN_00003168(self);
        capacity = SHORT_CAPACITY;
    } else {
        size = FUN_00003190(self);
        capacity = FUN_00003c50(self);
    }
    if (wanted < size)
        wanted = size;
    wanted = wanted + 1 < SHORT_CAPACITY + 1 ? SHORT_CAPACITY : FUN_000039b8(wanted + 1);
    if (wanted == capacity)
        return;

    char *block;
    char *old;
    bool willBeLong;
    if (wanted == SHORT_CAPACITY) {
        block = FUN_000031d0(self);
        willBeLong = false;
        old = FUN_000031b0(self);
    } else {
        if (wanted > capacity) {
            block = FUN_00003978(FUN_00003994(self), wanted, 0);
        } else {
            try {
                block = FUN_00003978(FUN_00003994(self), wanted, 0);
            } catch (...) {
                return;
            }
        }
        willBeLong = true;
        old = isLong ? FUN_000031b0(self) : FUN_000031d0(self);
    }
    *FUN_0000411c(old, old + size, block) = 0;
    if (isLong)
        FUN_00003900(FUN_00003994(self), old, capacity);
    FUN_000038c4(self, willBeLong);
    if (!willBeLong) {
        FUN_0000371c(self, size);
    } else {
        FUN_000031b0(self) = block;
        FUN_00003190(self) = size;
        FUN_00003880(self, wanted);
    }
}
