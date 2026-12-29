/* HSTMATCH module=hstp_trans_main.prx start=0x000ad468 end=0x000ad4d8 symbol=FUN_000ad468 lang=c99 */
/* Clone of src/eboot/FUN_000aaa74.c (hstclone.py tag u1r1s) corrected by an AI agent (Codex, gpt-6.3-astra): read the two character range fields; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

typedef struct RangeRecord {
    char pad00[0x24];
    float standReach;
    char pad28[0xec];
    float unk114;
} RangeRecord;

extern RangeRecord *FUN_000b6e80(CharaPlayer *);
float FUN_000ad468(CharaPlayer *self) {
  float a = FUN_000b6e80(self)->unk114 * 0.01f;
  return (a + 1.0f) * -(FUN_000b6e80(self)->standReach * 0.01f);
}
