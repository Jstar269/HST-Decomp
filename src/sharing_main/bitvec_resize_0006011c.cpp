/* HSTMATCH module=hstp_trans_main.prx start=0x0006011c end=0x0006026c symbol=FUN_0006011c lang=c++ */
/* Clone of src/eboot/bitvec_resize_0005f32c.cpp (hstclone.py tag a1224h): addresses substituted; exact match verified; names and types await human review. */
#include "hst/bitvec.h"
#include "hst/vec_reserve.h"

extern "C" {
void FUN_0000d530(void); /* abort */
void FUN_000600f0(void *stream, const char *format, ...);
void FUN_00000a00(void *pointer);
void *FUN_000111c0(void *destination, const void *source, unsigned bytes);
unsigned FUN_000605c0(BitVec *vector, unsigned extra);
void FUN_000604e0(BitIt first, unsigned count, const bool &value);
extern char DAT_002cc430[];
}

static inline void Reserve(BitVec *vector, unsigned size)
{
    unsigned words = (size - 1) / 32 + 1;
    unsigned *data = static_cast<unsigned *>(FUN_00000bcc(words * sizeof(unsigned)));
    if (data == 0) {
        FUN_000600f0(FUN_0000fe3c()->err, DAT_002cc430);
        FUN_0000d530();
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

extern "C" void FUN_0006011c(BitVec *vector, unsigned size, bool value)
{
    if (vector->size < size) {
        if (vector->cap * 32 < size) {
            Reserve(vector, FUN_000605c0(vector, size - vector->cap * 32));
        }
        unsigned oldSize = vector->size;
        BitIt first(vector->data + oldSize / 32, 1u << (oldSize % 32));
        vector->size = size;
        FUN_000604e0(first, size - oldSize, value);
    } else {
        vector->size = size;
    }
}
