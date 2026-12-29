/* HSTMATCH module=EBOOT.BIN start=0x001b61c4 end=0x001b62fc symbol=FUN_001b61c4 lang=c99 */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): use the player model and status record members; exact match verified; names and types await human review. */
#include "hst/player_record.h"

#define LCG_MUL 0x343fd /* constants of the global random generator */
#define LCG_ADD 0x269ec3
#define RAND_MASK 0x7fff

extern float DAT_0033876c;
extern Float4 DAT_00338760;
extern PlayerList *DAT_003386b0;
extern float DAT_002e99c0;
extern void *DAT_0034179c;
extern Float4 *FUN_00093838(void *a0);
extern void FUN_00022434(Float4 *out, Float4 *a, Float4 *b);
extern unsigned int *FUN_001b4e08(void);
extern void FUN_001b2bb8(void *a0, int a1);

/* If the position vector is active and close enough to the target, with a random 50% chance calls the
   global manager with id 187. */
void FUN_001b61c4(int unused, SlotPlayer *ctx)
{
  Float4 *vec = (DAT_0033876c > 0.0f) ? &DAT_00338760 : 0;
  if (vec != 0) {
    Float4 delta;
    FUN_00022434(&delta, vec, FUN_00093838(ctx->model));
    float x = delta.x;
    float z = delta.z;
    if (DAT_003386b0->status != 0 && DAT_003386b0->status->unk1d4 == 0) {
      if (x * x + z * z < DAT_002e99c0 * DAT_002e99c0) {
        unsigned int *state = FUN_001b4e08();
        unsigned int rng = *state;
        rng = rng * LCG_MUL + LCG_ADD;
        *state = rng;
        if ((float)((rng >> 16) & RAND_MASK) * 3.0517578e-05f < 0.5f) {
          FUN_001b2bb8(&DAT_0034179c, 187);
        }
      }
    }
  }
}
