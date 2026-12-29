/* HSTMATCH module=EBOOT.BIN start=0x0005f7d0 end=0x0005f848 symbol=FUN_0005f7d0 lang=c++ data=0x002d0f9c */
/* Clone of src/sharing_main/FUN_000605c0.cpp (hstclone.py tag s10171846c1r2e): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared bit vector and stream types, a Max helper, and the text in place; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002d0f9c-0x002d0fb3) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
/* Ghidra pseudocode (hstgen.py tag v0c) corrected by an AI agent: reuse the scaled size for the unsigned boundary and preserve the selected-local branch order; exact match verified; names and types await human review. */
#include "hst/bitvec.h"
#include "hst/vec_reserve.h"

extern "C" void FUN_0000d518(void);
extern "C" int FUN_0005f300(void *stream, const char *format, ...);
static inline const unsigned &Max(const unsigned &a, const unsigned &b) { return a < b ? b : a; }
extern "C" unsigned FUN_0005f7d0(BitVec *self, unsigned count)
{
  const unsigned bits = self->cap * 32;
  if (0xffffffffu - bits < count) {
    FUN_0005f300(FUN_0000fe3c()->err, "bitvector length error");
    FUN_0000d518();
  }
  return bits + Max(bits, count);
}
