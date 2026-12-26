/* HSTMATCH module=hstp_trans_main.prx start=0x001befdc end=0x001bf13c symbol=FUN_001befdc lang=c99 */
/* Reconstruction by an AI agent: port of play_random_voice_001bf13c.c from the same module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_table.h"

typedef struct VoiceEntry {
    int bank;
    u8 counts[4];
    const char *names[5];
} VoiceEntry;

typedef struct MatchState {
    char pad00[0x45];
    u8 unk45;
} MatchState;

extern VoiceEntry DAT_0038f030[];
extern MatchState *DAT_003e1e84;
extern u32 DAT_003eaac8;
extern const char DAT_00390e3c[];
extern const char DAT_00391030[];
extern const char DAT_003912e0[];
extern const char DAT_00390e78[];
extern void FUN_001bd5cc(const char *, const char *, const char *, int);
extern int FUN_00063a28(int, const char *, int);

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_001bd5cc(DAT_00390e3c, txt, DAT_00390e78, line); for (;;) {} } } while (0)

int FUN_001befdc(SlotTable *table, int idx, int sound_id)
{
    VoiceEntry *entry;
    int bank;
    int count;
    int sub;
    u32 seed;
    int pick;

    HST_ASSERT(idx >= 0 && idx < 4, DAT_00391030, 3335);
    HST_ASSERT(sound_id >= 0 && sound_id < 208, DAT_003912e0, 3336);
    entry = &DAT_0038f030[sound_id];
    int flag = (unsigned char)!DAT_003e1e84->unk45;
    int base = table->unk798[idx] != 0 ? 2 : 0;
    sub = base + flag;
    count = entry->counts[sub];
    if (count <= 0) {
        return -1;
    }
    bank = entry->bank;
    seed = DAT_003eaac8 * 214013 + 2531011;
    DAT_003eaac8 = seed;
    pick = (int)((seed >> 16) & 0x7fff) % count;
    if (bank == 195) {
        if (table->unk768[idx] != 0) {
            return FUN_00063a28(table->unk768[idx], entry->names[pick], 0);
        }
    }
    return -1;
}
