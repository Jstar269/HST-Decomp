/* HSTMATCH module=EBOOT.BIN start=0x002805fc end=0x002807d0 symbol=FUN_002805fc lang=c99 data=0x002fe8d4 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): read group 16 of the shared message bank; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002fe8d4-0x002fe8ea) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/text_bank_lookup.h"

extern int DAT_003415ac;

extern void FUN_002803d8(char *);
extern TextBank *FUN_0018c9f4(int);
extern void FUN_00114168(int, int, const void *, int, int);
extern void FUN_000143b0(char *, const void *, ...);

/* Picks a text for the message (one of three fallbacks or a table entry) and passes it on; the first arm
   also formats it into the buffer. */
void FUN_002805fc(char *buf, int useAlt, int formatToBuf, int arg)
{
  TextBank *n;
  const char *text;

  if (formatToBuf != 0) {
    n = FUN_0018c9f4(0x11);
    if (n->loaded == 0)
      text = TEXT_NOT_LOADED;
    else if (n->header->groupCount < 0x11)
      text = TEXT_NO_GROUP;
    else if (n->groups[16].count < 0x12)
      text = TEXT_NO_INDEX;
    else
      text = n->groups[16].strings[17];
    FUN_000143b0(buf, text, arg);
    FUN_00114168(DAT_003415ac, 6, buf, 0, 0);
  } else if (useAlt != 0) {
    n = FUN_0018c9f4(0x11);
    if (n->loaded == 0)
      text = TEXT_NOT_LOADED;
    else if (n->header->groupCount < 0x11)
      text = TEXT_NO_GROUP;
    else if (n->groups[16].count < 0x11)
      text = TEXT_NO_INDEX;
    else
      text = n->groups[16].strings[16];
    FUN_00114168(DAT_003415ac, 6, text, 0, 0);
    if (buf != 0)
      FUN_000143b0(buf, text);
  } else {
    FUN_002803d8("IllegalErrorMessage=\n");
    n = FUN_0018c9f4(0x11);
    if (n->loaded == 0)
      text = TEXT_NOT_LOADED;
    else if (n->header->groupCount < 0x11)
      text = TEXT_NO_GROUP;
    else if (n->groups[16].count < 0x11)
      text = TEXT_NO_INDEX;
    else
      text = n->groups[16].strings[16];
    FUN_00114168(DAT_003415ac, 6, text, 0, 0);
  }
}
