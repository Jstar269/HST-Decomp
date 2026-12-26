/* HSTMATCH module=EBOOT.BIN start=0x0005c854 end=0x0005c900 symbol=FUN_0005c854 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (Claude Opus 5.6); exact match verified; names and types await human review. */
#include "hst/light_set.h"

/* Sets the direction and the colour of light no; the caller gives the way the light shines. */
extern "C" void FUN_0005c854(LightSet *self, unsigned no, const Vec4 *direction, const Vec4 *color)
{
    unsigned size = no + 1;
    self->Grow(size);
    CopyVec4(&self->DirLights()[no].direction.x, &(&-*direction)->x);
    self->Grow(size);
    self->dirLightParam[no].color = *color;
}
