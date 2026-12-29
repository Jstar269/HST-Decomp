/* HSTMATCH module=hstp_trans_main.prx start=0x00101748 end=0x001017dc symbol=FUN_00101748 lang=c++ */
/* Clone of src/eboot/copy_mat4_000fc00c.cpp (hstclone.py tag c1707b): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the matrix as the second base class of the layout; exact match verified; names and types await human review. */
#include "hst/layout_offsets.h"

/* Sets the matrix of a layout and returns it. */
extern "C" Mat4 *FUN_00101748(MatrixLayout *layout, const Mat4 *matrix)
{
    Mat4 *dst = layout;
    *dst = *matrix;
    return &static_cast<Mat4 &>(*layout);
}
