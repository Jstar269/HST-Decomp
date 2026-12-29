/* HSTMATCH module=hstp_trans_main.prx start=0x0028f054 end=0x0028f060 symbol=FUN_0028f054 lang=c99 */
/* Clone of src/eboot/FUN_0027dc84.c (hstclone.py tag u4r3s) corrected by an AI agent (Codex, gpt-6.3-astra): read the PoolSub field at 0x74; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/entry_pool.h"

typedef struct PoolSub {
    char pad00[0x74];
    u32 unk74;
} PoolSub;

u32 FUN_0028f054(EntryPoolObj *self)
{
  return ((PoolSub *)self->sub)->unk74;
}
