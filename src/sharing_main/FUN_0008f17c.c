/* HSTMATCH module=hstp_trans_main.prx start=0x0008f17c end=0x0008f188 symbol=FUN_0008f17c lang=c99 */
/* Clone of src/eboot/FUN_0008d9a0.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the result is the address of the CSV reader in the shared sequence record, not a number; exact match verified; names and types await human review. */
#include "hst/scene_seq.h"

struct Unk_0008f17c {
    char pad00[0x3c];
    SceneSeq *seq;            /* 0x3c */
};

SeqCsvReader *FUN_0008f17c(struct Unk_0008f17c *self)
{
  return &self->seq->csv;
}
