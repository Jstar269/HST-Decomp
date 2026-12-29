/* HSTMATCH module=EBOOT.BIN start=0x00046fc0 end=0x00047004 symbol=FUN_00046fc0 lang=c99 */
/* Clone of src/sharing_main/FUN_00047318.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type all initialization fields at their stored widths; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  int unk0;
  int unk4;
  short unk8;
  char pad0a[2];
  int unkc;
  int unk10;
  int unk14;
  int unk18;
  s8 unk1c;
  char pad1d;
  short unk1e;
  short unk20;
  short unk22;
  short unk24;
} Record;

Record *FUN_00046fc0(Record *self)
{
  self->unk0 = 0;
  self->unk4 = 0;
  self->unk8 = 0;
  self->unkc = 0x3f800000;
  self->unk10 = 0x3f800000;
  self->unk14 = 0;
  self->unk18 = 0;
  self->unk1c = 0;
  self->unk1e = 0;
  self->unk20 = 0;
  self->unk22 = -32;
  self->unk24 = 16;
  return self;
}
