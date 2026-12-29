/* HSTMATCH module=EBOOT.BIN start=0x0008d9a0 end=0x0008d9ac symbol=FUN_0008d9a0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe1) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the result is the address of the CSV reader in the shared sequence record, not a number; exact match verified; names and types await human review. */
#include "hst/scene_seq.h"

struct Unk_0008d9a0 {
    char pad00[0x3c];
    SceneSeq *seq;            /* 0x3c */
};

SeqCsvReader *FUN_0008d9a0(struct Unk_0008d9a0 *self)
{
  return &self->seq->csv;
}
