/* HSTMATCH module=hstp_trans_main.prx start=0x0005625c end=0x000562d0 symbol=FUN_0005625c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared model types, the parameter is a pair of vectors, and it is passed on to the bounds getter; exact match verified; names and types await human review. */
#include "hst/model.h"

/* Bounds of a model: centre and extent. */
typedef struct Bounds {
  Float4 center;
  Float4 extent;
} Bounds;

extern Float4 *FUN_000224c0(Float4 *out, const Float4 *v, float scale);
extern void FUN_00054b5c(ModelResource *resource, Bounds *out);

/* Bounds of the model at its present scale; the last word of the extent becomes the square of the radius. */
void FUN_0005625c(Model *self, Bounds *out)
{
  float ratio;

  FUN_00054b5c(self->resource, out);
  ratio = self->scale / self->percent;
  FUN_000224c0(&out->center, &out->center, ratio);
  FUN_000224c0(&out->extent, &out->extent, ratio);
  out->extent.w = out->center.w * out->center.w;
}
