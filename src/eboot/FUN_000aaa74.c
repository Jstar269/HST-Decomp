/* HSTMATCH module=EBOOT.BIN start=0x000aaa74 end=0x000aaae4 symbol=FUN_000aaa74 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent (Codex, gpt-6.3-astra): read the two character range fields; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

typedef struct RangeRecord {
    char pad00[0x24];
    float standReach;
    char pad28[0xec];
    float unk114;
} RangeRecord;

extern RangeRecord *FUN_000b3c68(CharaPlayer *);
float FUN_000aaa74(CharaPlayer *self) {
  float a = FUN_000b3c68(self)->unk114 * 0.01f;
  return (a + 1.0f) * -(FUN_000b3c68(self)->standReach * 0.01f);
}
