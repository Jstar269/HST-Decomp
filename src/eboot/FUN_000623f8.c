/* HSTMATCH module=EBOOT.BIN start=0x000623f8 end=0x00062418 symbol=FUN_000623f8 lang=c99 */
/* Clone of src/sharing_main/FUN_000632e4.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the record and its byte field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  u32 unk0;
  u32 unk4;
  u8 unk8;
  char pad09[3];
  u32 unkc;
  u32 unk10;
} Record;

Record *FUN_000623f8(Record *self)
{
  self->unk0 = 0;
  self->unk4 = 0xffffffff;
  self->unk8 = 0;
  self->unkc = 0xffffffff;
  self->unk10 = 0;
  return self;
}
