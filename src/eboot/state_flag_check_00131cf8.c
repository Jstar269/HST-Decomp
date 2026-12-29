/* HSTMATCH module=EBOOT.BIN start=0x00131cf8 end=0x00131d58 symbol=FUN_00131cf8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: restructured as typed struct accesses (unsigned char flag, lbu) with 'if (mode == 7 && flag == 0) r = 1; else if (flag != 0) r = F();'; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on, and the game object is the Scene of hst/scene.h; exact match verified; names and types await human review. */
#include "hst/scene.h"
#include "hst/types.h"

typedef struct Sub {
    char pad00[0x78];
    u8 flag;                  /* 0x78 */
} Sub;

typedef struct Unk_00131cf8 {
    char pad00[0x80];
    Sub *sub;                 /* 0x80 */
} Unk_00131cf8;

extern Scene *DAT_003386b0;
extern int FUN_00131d58(Unk_00131cf8 *self);

u8 FUN_00131cf8(Unk_00131cf8 *self)
{
  u8 result = 0;
  if (DAT_003386b0->state == 7 && self->sub->flag == 0) {
    result = 1;
  } else if (self->sub->flag != 0) {
    result = FUN_00131d58(self);
  }
  return result;
}
