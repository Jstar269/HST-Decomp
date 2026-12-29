/* HSTMATCH module=EBOOT.BIN start=0x00050a80 end=0x00050b2c symbol=FUN_00050a80 lang=c99 */
/* Clone of src/sharing_main/FUN_00051394.c (hstclone.py tag u1ae): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the matrices have a type and come from the shared header of the 3D system; exact match verified; names and types await human review. */
#include "hst/model_system.h"

extern Float4x4 *FUN_00022570(Float4x4 *out, const Float4x4 *a, const Float4x4 *b);
extern const Float4x4 *FUN_0003ea00(struct CameraMatrices *);
extern const Float4x4 *FUN_0003ea08(struct CameraMatrices *);
extern const Float4x4 *FUN_0003ea10(struct CameraMatrices *);

/* Works out the combined matrices of the camera in use. */
void FUN_00050a80(ModelSystem *self)
{
  const Float4x4 *a;
  const Float4x4 *b;
  const Float4x4 *c;

  if (self->matrices) {
    a = FUN_0003ea00(self->matrices);
    b = FUN_0003ea08(self->matrices);
    c = FUN_0003ea10(self->matrices);
    FUN_00022570(&self->view, c, b);
    FUN_00022570(&self->projection, &self->view, a);
  }
}
