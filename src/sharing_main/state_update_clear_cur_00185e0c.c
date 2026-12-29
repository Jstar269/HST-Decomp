/* HSTMATCH module=hstp_trans_main.prx start=0x00185e0c end=0x00185ea8 symbol=FUN_00185e0c lang=c99 */
/* Clone of src/eboot/state_update_clear_cur_00179718.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7) corrected by an AI agent: the table symbol passed as &DAT_003eaad8 (addiu, not ori), the callee 0x1b1f7c takes the tested member as its dropped second argument, and the sign test is >= 0; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/list_host.h"

extern u8 DAT_003eaad8;
extern void FUN_0017da40();
extern void FUN_001819fc();
extern void FUN_0018905c();
extern void FUN_0018b0b4();
extern void FUN_0018cfb8();
extern int FUN_001c0010(void *, int);
extern void FUN_0020d6d4();

#define STATE_SKIP_SUBS 0x17 /* state in which the sub-objects are not updated */

/* Per-frame update: step the sub-objects, then drop the sound handle once its sound has ended. */
void FUN_00185e0c(ListHost *host)
{
  int alive;
  u32 state;
  
  FUN_0017da40();
  if (host->unk6c >= 2) {
    FUN_001819fc(host);
  }
  if (host->state != STATE_SKIP_SUBS) {
    FUN_0018cfb8(host->sub174);
    FUN_0018905c(host->sub178);
    FUN_0018b0b4(host->sub17c);
  }
  state = host->state;
  FUN_0020d6d4(state,host->unk90,0);
  if (host->soundHandle >= 0 && (alive = FUN_001c0010(&DAT_003eaad8, host->soundHandle), alive == 0)) {
    host->soundHandle = -1;
  }
}
