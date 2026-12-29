/* HSTMATCH module=hstp_trans_main.prx start=0x0013d2b0 end=0x0013d310 symbol=FUN_0013d2b0 lang=c99 */
/* Clone of src/eboot/state_flag_check_00131cf8.c (hstclone.py tag c20s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on, and the game object is the Scene of hst/scene.h; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: restructured as typed struct accesses (unsigned char flag, lbu) with 'if (mode == 7 && flag == 0) r = 1; else if (flag != 0) r = F();'; exact match verified; names and types await human review. */
#include "hst/scene.h"
#include "hst/types.h"

typedef struct Sub {
    char pad00[0x78];
    u8 flag;                  /* 0x78 */
} Sub;

typedef struct Unk_0013d2b0 {
    char pad00[0x80];
    Sub *sub;                 /* 0x80 */
} Unk_0013d2b0;

extern Scene *DAT_003e19f0;
extern int FUN_0013d310(Unk_0013d2b0 *self);

u8 FUN_0013d2b0(Unk_0013d2b0 *self)
{
  u8 result = 0;
  if (DAT_003e19f0->state == 7 && self->sub->flag == 0) {
    result = 1;
  } else if (self->sub->flag != 0) {
    result = FUN_0013d310(self);
  }
  return result;
}
