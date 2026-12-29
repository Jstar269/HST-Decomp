/* HSTMATCH module=hstp_trans_main.prx start=0x0005360c end=0x000536b4 symbol=FUN_0005360c lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Claude Code, claude-opus-5-6): typed the command list and its cursor; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[4];
  int flags;
  char pad08[0x28 - 8];
  u32 *cursor;
} CommandList;

extern u8 DAT_002cc260;
extern u32 DAT_003d44bc;
extern u32 *FUN_00036cd0(u32 *, u32);
extern u32 *FUN_00037324(u32 *, u32);
extern u32 *FUN_00053588(u32 *, void *);

void FUN_0005360c(CommandList *list)
{
  u32 *next = FUN_00036cd0(list->cursor, DAT_003d44bc);
  list->cursor = next;
  u32 *cmd = FUN_00037324(next, DAT_003d44bc);
  list->cursor = cmd;
  *cmd = 0x17000000;
  cmd = ++list->cursor;
  *cmd = (list->flags >= 0) | 0x1e000000;
  cmd = ++list->cursor;
  *cmd = 0xc0000301;
  ++list->cursor;
  list->cursor = FUN_00053588(list->cursor, &DAT_002cc260);
}
