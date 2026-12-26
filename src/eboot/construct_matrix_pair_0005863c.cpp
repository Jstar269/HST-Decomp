/* HSTMATCH module=EBOOT.BIN start=0x0005863c end=0x00058694 symbol=FUN_0005863c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/player_slot.h"


extern "C" Mat4 *FUN_00058694(Mat4 *dst, const Mat4 *src);
struct MatrixPair_0005863c {
    Mat4 first;
    Mat4 second;
    signed char unk80;
    signed char unk81;
    unsigned char pad82[0x90 - 0x82];

    MatrixPair_0005863c(const MatrixPair_0005863c &src)
    {
        FUN_00058694(&first, &src.first);
        FUN_00058694(&second, &src.second);
        unk80 = src.unk80;
        unk81 = src.unk81;
    }
};

inline void *operator new(unsigned int, void *place)
{
    return place;
}

extern "C" void FUN_0005863c(void *, MatrixPair_0005863c *dst,
                              const MatrixPair_0005863c &src)
{
    new (dst) MatrixPair_0005863c(src);
}
