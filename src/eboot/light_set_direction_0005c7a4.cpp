/* HSTMATCH module=EBOOT.BIN start=0x0005c7a4 end=0x0005c810 symbol=FUN_0005c7a4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (Claude Opus 5.6); exact match verified; names and types await human review. */
#include "hst/light_set.h"

/* Sets the direction of light no; the caller gives the way the light shines. */
extern "C" void FUN_0005c7a4(LightSet *self, unsigned no, const Vec4 *direction)
{
    unsigned size = no + 1;
    self->Grow(size);
    CopyVec4(&self->DirLights()[no].direction.x, &(&-*direction)->x);
}
