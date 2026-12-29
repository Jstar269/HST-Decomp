/* HSTMATCH module=hstp_trans_main.prx start=0x001c3e84 end=0x001c3fbc symbol=FUN_001c3e84 lang=c99 */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): use the player model and status record members; exact match verified; names and types await human review. */
#include "hst/player_record.h"

#define LCG_MUL 0x343fd /* constants of the global random generator */
#define LCG_ADD 0x269ec3
#define RAND_MASK 0x7fff

extern float DAT_003e1aac;
extern Float4 DAT_003e1aa0;
extern PlayerList *DAT_003e19f0;
extern float DAT_0039157c;
extern void *DAT_003eaad8;
extern Float4 *FUN_0009575c(void *a0);
extern void FUN_0002245c(Float4 *out, Float4 *a, Float4 *b);
extern unsigned int *FUN_001c2a1c(void);
extern void FUN_001c0ce8(void *a0, int a1);

/* If the position vector is active and close enough to the target, with a random 50% chance calls the
   global manager with id 187. */
void FUN_001c3e84(int unused, SlotPlayer *ctx)
{
  Float4 *vec = (DAT_003e1aac > 0.0f) ? &DAT_003e1aa0 : 0;
  if (vec != 0) {
    Float4 delta;
    FUN_0002245c(&delta, vec, FUN_0009575c(ctx->model));
    float x = delta.x;
    float z = delta.z;
    if (DAT_003e19f0->status != 0 && DAT_003e19f0->status->unk1d4 == 0) {
      if (x * x + z * z < DAT_0039157c * DAT_0039157c) {
        unsigned int *state = FUN_001c2a1c();
        unsigned int rng = *state;
        rng = rng * LCG_MUL + LCG_ADD;
        *state = rng;
        if ((float)((rng >> 16) & RAND_MASK) * 3.0517578e-05f < 0.5f) {
          FUN_001c0ce8(&DAT_003eaad8, 187);
        }
      }
    }
  }
}
