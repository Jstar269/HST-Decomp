/* HSTMATCH module=hstp_trans_main.prx start=0x00185a08 end=0x00185adc symbol=FUN_00185a08 lang=c99 rodata=0x002d2488 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the host object comes from its shared header, and the lists are arrays of pointers; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/list_host.h"

extern const char DAT_00387a88[];
extern const char DAT_00387ac4[];
extern const char DAT_00387c04[];
extern void FUN_00177f38(const char *format, const char *condition, const char *file, int line);

/* First word of the index'th record in the second list family chosen by kind; 0 for kind 0. */
u32 FUN_00185a08(ListHost *host, u32 kind, int index)
{
  u32 value;

  switch (kind) {
  case 0:
    value = 0;
    break;
  case 1:
    value = *((u32 **)host->list1b.data)[index];
    break;
  case 2:
    value = *((u32 **)host->list2b.data)[index];
    break;
  case 3:
  case 4:
    value = *((u32 **)host->list3.data)[index];
    break;
  case 5:
    if (host->shared == 0) {
      FUN_00177f38(DAT_00387a88, DAT_00387c04, DAT_00387ac4, 0x1e39);
      for (;;) {
      }
    }
    value = *((u32 **)host->shared->data)[index];
    break;
  default:
    value = 0;
  }
  return value;
}
