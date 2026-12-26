/* HSTMATCH module=hstp_trans_main.prx start=0x000592c4 end=0x0005931c symbol=FUN_000592c4 lang=c++ */
/* Clone of src/eboot/construct_matrix_pair_0005863c.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/player_slot.h"


extern "C" Mat4 *FUN_0005931c(Mat4 *dst, const Mat4 *src);
struct MatrixPair_000592c4 {
    Mat4 first;
    Mat4 second;
    signed char unk80;
    signed char unk81;
    unsigned char pad82[0x90 - 0x82];

    MatrixPair_000592c4(const MatrixPair_000592c4 &src)
    {
        FUN_0005931c(&first, &src.first);
        FUN_0005931c(&second, &src.second);
        unk80 = src.unk80;
        unk81 = src.unk81;
    }
};

inline void *operator new(unsigned int, void *place)
{
    return place;
}

extern "C" void FUN_000592c4(void *, MatrixPair_000592c4 *dst,
                              const MatrixPair_000592c4 &src)
{
    new (dst) MatrixPair_000592c4(src);
}
