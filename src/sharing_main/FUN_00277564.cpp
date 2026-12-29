/* HSTMATCH module=hstp_trans_main.prx start=0x00277564 end=0x002775dc symbol=FUN_00277564 lang=c++ */
/* Clone of src/eboot/FUN_0026665c.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/mover.h"

struct Vec4 {
  float f[4];
  Vec4() {}
  Vec4(const Vec4& other) {
    f[0] = other.f[0];
    f[1] = other.f[1];
    f[2] = other.f[2];
    f[3] = other.f[3];
  }
} __attribute__((aligned(16)));

extern "C" void FUN_0002245c(Vec4 *out, void *param_1, void *param_2);
extern "C" void FUN_002779a0(void *param_1, Vec4 param_2, int param_3);
extern "C" void FUN_00277a98(void *param_1);

static inline Vec4 MakeVec4(void *param_1, void *param_2)
{
  Vec4 result;
  FUN_0002245c(&result, param_1, param_2);
  return result;
}

/* Steps the heading from the latched vector difference (when enabled), updates the body and remembers the heading. */
extern "C" void FUN_00277564(Mover *self)
{
  if (self->unk160 != 0)
    FUN_002779a0(self, MakeVec4(self->unk150, self->unk130), 0);
  FUN_00277a98(self);
  self->prevHeading = self->heading;
}
