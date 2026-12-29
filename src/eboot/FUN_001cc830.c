/* HSTMATCH module=EBOOT.BIN start=0x001cc830 end=0x001cc880 symbol=FUN_001cc830 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent (Codex, gpt-6.3-astra): clear the layout byte through the panel handle; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/name_box_owner.h"

extern NameService *DAT_0033b574;
extern void FUN_001cc8e8();
extern char FUN_002869cc();

/* Hands the second name buffer to a global service, then clears it. */
void FUN_001cc830(NameBoxOwner *self)
{
  FUN_002869cc(DAT_0033b574->sub,self->nameB,1);
  self->nameB[0] = 0;
  ((NameBoxLayout *)self->panel->unk20)->unk6d = 0;
  FUN_001cc8e8(self);
}
