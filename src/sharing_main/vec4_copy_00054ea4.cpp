/* HSTMATCH module=hstp_trans_main.prx start=0x00054ea4 end=0x00054f10 symbol=FUN_00054ea4 lang=c++ */
/* Clone of src/eboot/vec4_copy_00054358.cpp (hstclone.py tag c072507): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared model types; the block reader is a member, and the vectors have a type; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag g1) corrected by an AI agent: typed four-float copy of a stack result; exact match verified; names and types await human review. */
#include "hst/model.h"

extern "C" {
BlockSlot *FUN_0002e7f8(BlockReader *);
void FUN_00022570(Float4 *out, const Float4x4 *matrix, const Float4 *v);
}

/* The fourth vector of the model's bounds block, transformed by a matrix. */
extern "C" void FUN_00054ea4(Float4 *dst, ModelResource *resource, const Float4x4 *matrix)
{
  Float4 v;
  const Float4 *pts = (const Float4 *)FUN_0002e7f8(&resource->data->reader)->ptr;
  FUN_00022570(&v, matrix, &pts[3]);
  dst->x = v.x;
  dst->y = v.y;
  dst->z = v.z;
  dst->w = v.w;
}
