/* HSTMATCH module=hstp_trans_main.prx start=0x00044ee4 end=0x00044f4c symbol=FUN_00044ee4 lang=c99 data=0x003757c0 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the heap is a pointer, and the error stream comes from the shared type; exact match verified; names and types await human review. Data: its string literals (2 strings, 0x003757c0-0x003757fd) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/vec_reserve.h"

extern void *DAT_003b927c;    /* the heap of the font library's strings */
extern Reent *FUN_0000fe3c(void);
extern int FUN_00042c40(void *stream, const char *format, ...);
extern void *FUN_000e3638(const char *name, int size, int, int);
extern void FUN_002ad2dc(void);

#define STRING_HEAP_SIZE 0x26c00

/* Makes the heap of the font library's strings; -1 when there is no memory for it. */
int FUN_00044ee4(void)
{
  FUN_002ad2dc();
  DAT_003b927c = FUN_000e3638("gf_string_allocator", STRING_HEAP_SIZE, 0, 0);
  if (DAT_003b927c == 0) {
    FUN_00042c40(FUN_0000fe3c()->err, "fatal error : can not allocate gfstring\n");
    return -1;
  }
  return 0;
}
