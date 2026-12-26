/* HSTMATCH module=EBOOT.BIN start=0x0005f32c end=0x0005f47c symbol=FUN_0005f32c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/bitvec.h"
#include "hst/vec_reserve.h"

extern "C" {
void FUN_0005f300(void *stream, const char *format, ...);
void FUN_00000a00(void *pointer);
void *FUN_000111c0(void *destination, const void *source, unsigned bytes);
unsigned FUN_0005f7d0(BitVec *vector, unsigned extra);
void FUN_0005f6f0(BitIt first, unsigned count, const bool &value);
extern char DAT_002bc5e0[];
}

static inline void Reserve(BitVec *vector, unsigned size)
{
    unsigned words = (size - 1) / 32 + 1;
    unsigned *data = static_cast<unsigned *>(FUN_00000bcc(words * sizeof(unsigned)));
    if (data == 0) {
        FUN_0005f300(FUN_0000fe3c()->err, DAT_002bc5e0);
        FUN_0000d518();
    }
    if (vector->data != 0) {
        if (vector->size != 0) {
            unsigned *end = vector->data + (vector->size - 1) / 32 + 1;
            FUN_000111c0(data, vector->data, (end - vector->data) * sizeof(unsigned));
        }
        FUN_00000a00(vector->data);
    }
    vector->data = data;
    vector->cap = words;
}

extern "C" void FUN_0005f32c(BitVec *vector, unsigned size, bool value)
{
    if (vector->size < size) {
        if (vector->cap * 32 < size) {
            Reserve(vector, FUN_0005f7d0(vector, size - vector->cap * 32));
        }
        unsigned oldSize = vector->size;
        BitIt first(vector->data + oldSize / 32, 1u << (oldSize % 32));
        vector->size = size;
        FUN_0005f6f0(first, size - oldSize, value);
    } else {
        vector->size = size;
    }
}
