/* HSTMATCH module=EBOOT.BIN start=0x0027dc84 end=0x0027dc90 symbol=FUN_0027dc84 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): read the PoolSub field at 0x74; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/entry_pool.h"

typedef struct PoolSub {
    char pad00[0x74];
    u32 unk74;
} PoolSub;

u32 FUN_0027dc84(EntryPoolObj *self)
{
  return ((PoolSub *)self->sub)->unk74;
}
