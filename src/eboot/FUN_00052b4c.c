/* HSTMATCH module=EBOOT.BIN start=0x00052b4c end=0x00052bf4 symbol=FUN_00052b4c lang=c99 */
/* Clone of src/sharing_main/FUN_0005360c.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): typed the command list and its cursor; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[4];
  int flags;
  char pad08[0x28 - 8];
  u32 *cursor;
} CommandList;

extern u8 DAT_002bc410;
extern u32 DAT_0032b17c;
extern u32 *FUN_00036ca8(u32 *, u32);
extern u32 *FUN_000372fc(u32 *, u32);
extern u32 *FUN_00052ac8(u32 *, void *);

void FUN_00052b4c(CommandList *list)
{
  u32 *next = FUN_00036ca8(list->cursor, DAT_0032b17c);
  list->cursor = next;
  u32 *cmd = FUN_000372fc(next, DAT_0032b17c);
  list->cursor = cmd;
  *cmd = 0x17000000;
  cmd = ++list->cursor;
  *cmd = (list->flags >= 0) | 0x1e000000;
  cmd = ++list->cursor;
  *cmd = 0xc0000301;
  ++list->cursor;
  list->cursor = FUN_00052ac8(list->cursor, &DAT_002bc410);
}
