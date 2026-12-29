/* HSTMATCH module=hstp_trans_main.prx start=0x001bc520 end=0x001bc52c symbol=FUN_001bc520 lang=c99 */
/* Clone of src/eboot/FUN_001aee48.c (hstclone.py tag x23) corrected by an AI agent (Codex, gpt-6.3-astra): read the ListScreen field at 0xaa4; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct ListScreen {
    char pad00[0xaa4];
    u8 unkaa4;
} ListScreen;

typedef struct ListScreenOwner {
    char pad00[0x8];
    ListScreen *object;
} ListScreenOwner;

u8 FUN_001bc520(ListScreenOwner *self)
{
  return self->object->unkaa4;
}
