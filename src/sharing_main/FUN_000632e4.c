/* HSTMATCH module=hstp_trans_main.prx start=0x000632e4 end=0x00063304 symbol=FUN_000632e4 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): type the record and its byte field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  u32 unk0;
  u32 unk4;
  u8 unk8;
  char pad09[3];
  u32 unkc;
  u32 unk10;
} Record;

Record *FUN_000632e4(Record *self)
{
  self->unk0 = 0;
  self->unk4 = 0xffffffff;
  self->unk8 = 0;
  self->unkc = 0xffffffff;
  self->unk10 = 0;
  return self;
}
