/* HSTMATCH module=EBOOT.BIN start=0x000fc00c end=0x000fc0a0 symbol=FUN_000fc00c lang=c++ */
/* Ghidra pseudocode (hstgen.py tag s256a) corrected by an AI agent; corrected by an AI agent (Claude Code, claude-opus-5-6): the matrix as the second base class of the layout; exact match verified; names and types await human review. */
#include "hst/layout_offsets.h"

/* Sets the matrix of a layout and returns it. */
extern "C" Mat4 *FUN_000fc00c(MatrixLayout *layout, const Mat4 *matrix)
{
    Mat4 *dst = layout;
    *dst = *matrix;
    return &static_cast<Mat4 &>(*layout);
}
