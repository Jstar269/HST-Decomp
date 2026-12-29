/* HSTMATCH module=hstp_trans_main.prx start=0x00051394 end=0x00051440 symbol=FUN_00051394 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1gs) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the matrices have a type and come from the shared header of the 3D system; exact match verified; names and types await human review. */
#include "hst/model_system.h"

extern Float4x4 *FUN_00022598(Float4x4 *out, const Float4x4 *a, const Float4x4 *b);
extern const Float4x4 *FUN_0003ea28(struct CameraMatrices *);
extern const Float4x4 *FUN_0003ea30(struct CameraMatrices *);
extern const Float4x4 *FUN_0003ea38(struct CameraMatrices *);

/* Works out the combined matrices of the camera in use. */
void FUN_00051394(ModelSystem *self)
{
  const Float4x4 *a;
  const Float4x4 *b;
  const Float4x4 *c;

  if (self->matrices) {
    a = FUN_0003ea28(self->matrices);
    b = FUN_0003ea30(self->matrices);
    c = FUN_0003ea38(self->matrices);
    FUN_00022598(&self->view, c, b);
    FUN_00022598(&self->projection, &self->view, a);
  }
}
