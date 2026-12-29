/* HSTMATCH module=hstp_trans_main.prx start=0x001e8e6c end=0x001e8ed8 symbol=FUN_001e8e6c lang=c99 */
/* Clone of src/eboot/apply_vector_and_update_001dad88.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed the float vector and helper argument order; readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Ctx {
  char pad00[0x5bc];
  int handle;       /* 0x5bc, passed to the vector lookup */
} Ctx;

extern u32 DAT_003e19f0;
extern Ctx *FUN_00089f84(u32);
extern float *FUN_0009575c(int);
extern void FUN_001e8f98(float, void *, const float *);
extern void FUN_001e9328(void *);

/* Copy the looked-up four-float vector, apply it to the object, then update the object. */
void FUN_001e8e6c(void *obj)
{
  Ctx *ctx = FUN_00089f84(DAT_003e19f0);
  float *source = FUN_0009575c(ctx->handle);
  float vec[4];
  vec[0] = source[0];
  vec[1] = source[1];
  vec[2] = source[2];
  vec[3] = source[3];
  FUN_001e8f98(0.0f, obj, vec);
  FUN_001e9328(obj);
}
