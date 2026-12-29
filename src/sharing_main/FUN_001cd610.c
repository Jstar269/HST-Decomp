/* HSTMATCH module=hstp_trans_main.prx start=0x001cd610 end=0x001cd708 symbol=FUN_001cd610 lang=c99 */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): typed flags and setup table; the row is taken through a checked getter, the state test is two comparisons; exact match verified; names and types await human review. */
#include "hst/slot_block.h"

extern void FUN_001c9440(const char *, const char *, const char *, int);
extern const char DAT_00391910[], DAT_00391c24[], DAT_00391964[];
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_001c9440(DAT_00391910, DAT_00391c24, DAT_00391964, line); for (;;) {} } } while (0)
typedef struct E2 { char a, b; } E2;
typedef struct EntryFlags {
    char pad00[0x34c];
    E2 entries[640];
} EntryFlags;

extern SetupData *DAT_003ea8e8;
extern void FUN_001c98a0(void *p);

/* Row i of the table, 0 when there is none. */
static inline SetupEntry *EntryAt(SetupTable *table, int i)
{
    if (i >= 0 && i < SETUP_ENTRY_COUNT)
        return &table->entries[i];
    return 0;
}

void FUN_001cd610(EntryFlags *self, int idx, int val)
{
    E2 *e;
    if (idx >= 0 && idx < 640)
        e = &self->entries[idx];
    else
        e = 0;
    if (e != 0) {
        HST_ASSERT(val >= 0 && val < 7, 1926);
        unsigned char state = val;
        e->a = state;
        if (state == 4 || state == 5) {
            if (DAT_003ea8e8 != 0) {
                int i;
                for (i = 0; i < SETUP_ENTRY_COUNT; i++) {
                    FUN_001c98a0(EntryAt(&DAT_003ea8e8->table, i));
                }
            }
        }
    }
}
