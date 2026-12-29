/* HSTMATCH module=hstp_trans_main.prx start=0x00197338 end=0x00197458 symbol=FUN_00197338 lang=c++ */
/* Clone of src/eboot/advance_blend_0018abec.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: const-reference clamp as in 0x18b2bc, the blend weight kept in a local (1.0f - clamped), second store of (1.0f - w) * 8.0f; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/phase_screen.h"

#define BLEND_FRAMES 3 /* frames the blend phase lasts */

/* Pane whose two float parameters are driven by the blend. */
struct BlendPane {
  char pad00[0x64];
  float inverse;  /* 0x64 (1 - weight) * 8 */
  char pad68[0x78 - 0x68];
  float weight;   /* 0x78 */
};

extern "C" {
extern float DAT_003881f8; /* clamp lower bound */
extern float DAT_003881fc; /* clamp upper bound */
extern char DAT_003881c4[];
extern float FUN_0000ce54(float param_1,float param_2);
extern void FUN_00108dac(PhaseScreen *);
extern BlendPane *FUN_00109304(PhaseScreen *, u8 *, int);
extern void FUN_00197158(PhaseScreen *, int);
}

static inline float Clamp(const float &value, const float &lo, const float &hi)
{
  return value < lo ? lo : (!(value > hi) ? value : hi);
}

/* Blend phase: ease the pane weight towards 1 over BLEND_FRAMES frames, then move on. */
extern "C" void FUN_00197338(PhaseScreen *self)
{
  BlendPane *pane;
  float ratio;
  float clamped;
  float w;
  
  self->frame = self->frame + 1;
  ratio = FUN_0000ce54(3.0f - (float)self->frame,2.0f);
  clamped = FUN_0000ce54(3.0f,2.0f);
  ratio = ratio / clamped;
  clamped = Clamp(ratio,DAT_003881f8,DAT_003881fc);
  w = 1.0f - clamped;
  pane = FUN_00109304(self,(u8 *)DAT_003881c4,0);
  pane->inverse = (1.0f - w) * 8.0f;
  pane->weight = w;
  FUN_00108dac(self);
  if (self->frame >= BLEND_FRAMES) {
    FUN_00197158(self,1);
  }
}
