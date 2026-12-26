/* HSTMATCH module=hstp_trans_main.prx start=0x0005d42c end=0x0005d4d0 symbol=FUN_0005d42c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (Claude Opus 5.6); exact match verified; names and types await human review. */
#include "hst/light_set.h"

extern "C" {
void FUN_0005d4d0(...);
extern const char DAT_00376d3c[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00376d68[]; /* "no < BULK_OF(dirLightParam)" */
extern const char DAT_00376d84[]; /* "scene.cpp" */
}

#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_0005d4d0(DAT_00376d3c, DAT_00376d68, DAT_00376d84, line); for (;;) {} } } while (0)

/* Sets the direction of light no; the caller gives the way the light shines. */
extern "C" void FUN_0005d42c(LightSet *self, unsigned no, const Vec4 *direction)
{
    HST_ASSERT(no < BULK_OF(self->dirLightParam), 398);
    unsigned size = no + 1;
    self->Grow(size);
    CopyVec4(&self->DirLights()[no].direction.x, &(&-*direction)->x);
}
