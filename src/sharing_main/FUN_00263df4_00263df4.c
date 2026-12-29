/* HSTMATCH module=hstp_trans_main.prx start=0x00263df4 end=0x00263ee8 symbol=FUN_00263df4 lang=c99 */
/* Clone of src/eboot/FUN_00253974_00253974.c with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the lookup is TextGet() of hst/text_bank_lookup.h; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/text_bank_lookup.h"
#include "hst/mode_text.h"

extern ModeText DAT_002dac80[];
extern TextBank * FUN_001991d4(int);

/* Returns label `index` of mode `mode` (modes 5 and 6 are shifted by one). */
const char * FUN_00263df4(int mode,int index)
{
  switch (mode) {
    case 5:
    case 6:
      index = index + 1;
      break;
  }
  return TextGet(FUN_001991d4(DAT_002dac80[mode].bank),DAT_002dac80[mode].group,index);
}
