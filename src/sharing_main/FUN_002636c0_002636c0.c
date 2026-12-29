/* HSTMATCH module=hstp_trans_main.prx start=0x002636c0 end=0x00263794 symbol=FUN_002636c0 lang=c99 */
/* Clone of src/eboot/FUN_0025336c_0025336c.c with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the lookup is TextGet() of hst/text_bank_lookup.h; exact match verified; names and types await human review. */
#include "hst/types.h"
#define HST_TEXT_BANK_SHARING
#include "hst/text_bank_lookup.h"

#define TEXT_BANK_LABELS 0x12

extern u32 DAT_003e1a08;
extern u32 FUN_0008f170();
extern void FUN_0011988c(u32, const char *, int);
extern TextBank * FUN_001991d4(int);

/* Looks up string (group, index) of bank 0x12 and hands it to FUN_0011988c together with the object from FUN_0008f170. */
void FUN_002636c0(int group,int index)
{
  const char *text;
  u32 target;

  text = TextGet(FUN_001991d4(TEXT_BANK_LABELS),group,index);
  target = FUN_0008f170(DAT_003e1a08);
  FUN_0011988c(target,text,0);
}
