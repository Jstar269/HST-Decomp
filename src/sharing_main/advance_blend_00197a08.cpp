/* HSTMATCH module=hstp_trans_main.prx start=0x00197a08 end=0x00197b20 symbol=FUN_00197a08 lang=c++ */
/* Clone of src/eboot/advance_blend_0018b2bc.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2/v0) corrected by an AI agent: reconstructed the const-reference clamp and comparison shape; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/phase_screen.h"
#include "hst/fade_pane.h"

enum {
  BLEND_FRAMES = 3,   /* frames the blend runs before the phase ends */
  PHASE_IDLE = 4      /* phase entered when the blend is done */
};

extern "C" {
extern float DAT_00388230;
extern float DAT_00388234;
extern char DAT_003881c4[];
extern float FUN_0000ce54(float param_1,float param_2);
extern void FUN_00108dac(PhaseScreen *);
extern FadeNode *FUN_00109304(PhaseScreen *, u8 *, int);
extern void FUN_00197158(PhaseScreen *, int);
}

static inline float Clamp(const float &value, const float &lo, const float &hi)
{
  return value < lo ? lo : (!(value > hi) ? value : hi);
}

/* One step of the blend-in: advances the frame counter, eases the node's alpha and slide offset, and ends the phase after BLEND_FRAMES. */
extern "C" void FUN_00197a08(PhaseScreen *self)
{
  FadeNode *node;
  float ease;
  float blend;
  
  self->frame = self->frame + 1;
  ease = FUN_0000ce54(3.0f - (float)self->frame,2.0f);
  blend = FUN_0000ce54(3.0f,2.0f);
  ease = ease / blend;
  blend = Clamp(ease,DAT_00388230,DAT_00388234);
  node = FUN_00109304(self,(u8 *)DAT_003881c4,0);
  node->y = -(1.0f - blend) * 8.0f;
  node->alpha = blend;
  FUN_00108dac(self);
  if (self->frame >= BLEND_FRAMES) {
    FUN_00197158(self,PHASE_IDLE);
  }
}
