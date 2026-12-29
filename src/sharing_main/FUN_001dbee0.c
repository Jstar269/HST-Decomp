/* HSTMATCH module=hstp_trans_main.prx start=0x001dbee0 end=0x001dbeec symbol=FUN_001dbee0 lang=c99 */
/* Clone of src/eboot/FUN_001cd804.c (hstclone.py tag u4r3s) corrected by an AI agent (Codex, gpt-6.3-astra): read the StateData field at 0x2c; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct StateData {
    char pad00[0x2c];
    u32 unk2c;
} StateData;

typedef struct StateDataOwner {
    char pad00[0x15c];
    StateData *object;
} StateDataOwner;

u32 FUN_001dbee0(StateDataOwner *self)
{
  return self->object->unk2c;
}
