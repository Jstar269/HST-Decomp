/* HSTMATCH module=EBOOT.BIN start=0x0022c9f4 end=0x0022ca58 symbol=FUN_0022c9f4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the character is passed on to the check, and its counter is an element of the array of the save data; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/save_file.h"

#define UNSEEN_LIMIT 200

extern SaveFile *DAT_003415a8;
extern void FUN_001bf62c(int *table, int character, int value);
extern bool FUN_0022ca58(int character);

void FUN_0022c9f4(int character)
{
  if (!FUN_0022ca58(character)) {
    DAT_003415a8->unseen[character] = UNSEEN_LIMIT;
  }
  FUN_001bf62c(DAT_003415a8->table, character, 4);
}
