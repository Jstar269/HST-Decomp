/* HSTMATCH module=hstp_trans_main.prx start=0x0008b104 end=0x0008b17c symbol=FUN_0008b104 lang=c99 */
/* Clone of src/eboot/FUN_00089a44_00089a44.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: fixed the callback prototype, float constants, and integer return type; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void *DAT_003daec8;
extern void *DAT_003e1f60;
extern void FUN_00064bcc(float param_1,float param_2,void *param_3,int param_4);
extern void FUN_0008c400();
extern u32 FUN_0008c498();
extern int FUN_00100c40(void *param_1);

typedef struct StateObj {
  char pad00[0x40];
  u32 state;      /* 0x40 */
} StateObj;

#define STATE_AFTER_UPDATE 4

void FUN_0008b104(StateObj *self)
{
  int ok;
  
  ok = FUN_00100c40(DAT_003e1f60);
  if (ok != 0) {
    FUN_0008c400(self);
    ok = FUN_0008c498(self);
    if (ok != 0) {
      self->state = STATE_AFTER_UPDATE;
    FUN_00064bcc(65264.0f,-1.0f,DAT_003daec8,0xf);
    }
  }
}
