/* HSTMATCH module=EBOOT.BIN start=0x000556b0 end=0x00055724 symbol=FUN_000556b0 lang=c99 */
/* Clone of src/sharing_main/FUN_0005625c.c (hstclone.py tag c20r): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared model types, the parameter is a pair of vectors, and it is passed on to the bounds getter; exact match verified; names and types await human review. */
#include "hst/model.h"

/* Bounds of a model: centre and extent. */
typedef struct Bounds {
  Float4 center;
  Float4 extent;
} Bounds;

extern Float4 *FUN_00022498(Float4 *out, const Float4 *v, float scale);
extern void FUN_00054010(ModelResource *resource, Bounds *out);

/* Bounds of the model at its present scale; the last word of the extent becomes the square of the radius. */
void FUN_000556b0(Model *self, Bounds *out)
{
  float ratio;

  FUN_00054010(self->resource, out);
  ratio = self->scale / self->percent;
  FUN_00022498(&out->center, &out->center, ratio);
  FUN_00022498(&out->extent, &out->extent, ratio);
  out->extent.w = out->center.w * out->center.w;
}
