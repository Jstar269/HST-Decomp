/* HSTMATCH module=EBOOT.BIN start=0x0006b480 end=0x0006b56c symbol=FUN_0006b480 lang=c99 */
/* Clone of src/sharing_main/record_copy_0006ca68.c (hstclone.py tag u1ae): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the record payload and preserve each scalar copy; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char unk00[0x40];
  char unk40[0x10];
  char unk50[0x10];
  float unk60;
  float unk64;
  float unk68;
  u32 unk6c;
  u32 unk70;
  float unk74;
  float unk78;
  float unk7c;
  float unk80;
  float unk84;
  float unk88;
  float unk8c;
  float unk90;
  u8 unk94;
  u8 unk95;
  u8 unk96;
  u8 unk97;
  u8 unk98;
} RecordData;

typedef struct {
  u32 key;
  char pad04[12];
  RecordData data;
} Record;

extern u32 *FUN_0004c644();
extern u32 *FUN_00058694();

Record *FUN_0006b480(Record *dst, Record *src)
{
  dst->key = src->key;
  FUN_00058694(dst->data.unk00, src->data.unk00);
  FUN_0004c644(dst->data.unk40, src->data.unk40);
  FUN_0004c644(dst->data.unk50, src->data.unk50);
  dst->data.unk60 = src->data.unk60;
  dst->data.unk64 = src->data.unk64;
  dst->data.unk68 = src->data.unk68;
  dst->data.unk6c = src->data.unk6c;
  dst->data.unk70 = src->data.unk70;
  dst->data.unk74 = src->data.unk74;
  dst->data.unk78 = src->data.unk78;
  dst->data.unk7c = src->data.unk7c;
  dst->data.unk80 = src->data.unk80;
  dst->data.unk84 = src->data.unk84;
  dst->data.unk88 = src->data.unk88;
  dst->data.unk8c = src->data.unk8c;
  dst->data.unk90 = src->data.unk90;
  dst->data.unk94 = src->data.unk94;
  dst->data.unk95 = src->data.unk95;
  dst->data.unk96 = src->data.unk96;
  dst->data.unk97 = src->data.unk97;
  dst->data.unk98 = src->data.unk98;
  return dst;
}
