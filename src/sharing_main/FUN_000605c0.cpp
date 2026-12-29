/* HSTMATCH module=hstp_trans_main.prx start=0x000605c0 end=0x00060638 symbol=FUN_000605c0 lang=c++ data=0x00376dec */
/* Ghidra pseudocode (hstgen.py tag v0c) corrected by an AI agent: reuse the scaled size for the unsigned boundary and preserve the selected-local branch order; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared bit vector and stream types, a Max helper, and the text in place; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x00376dec-0x00376e03) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/bitvec.h"
#include "hst/vec_reserve.h"

extern "C" void FUN_0000d530(void);
extern "C" int FUN_000600f0(void *stream, const char *format, ...);
static inline const unsigned &Max(const unsigned &a, const unsigned &b) { return a < b ? b : a; }
extern "C" unsigned FUN_000605c0(BitVec *self, unsigned count)
{
  const unsigned bits = self->cap * 32;
  if (0xffffffffu - bits < count) {
    FUN_000600f0(FUN_0000fe3c()->err, "bitvector length error");
    FUN_0000d530();
  }
  return bits + Max(bits, count);
}
