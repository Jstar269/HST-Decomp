/* HSTMATCH module=EBOOT.BIN start=0x00069c5c end=0x00069d48 symbol=FUN_00069c5c lang=c99 */
/* Clone of src/sharing_main/record_copy_0006b16c.c (hstclone.py tag u1ae): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the record payload and preserve each scalar copy; exact match verified; names and types await human review. */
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

Record *FUN_00069c5c(Record *dst, u32 *key, RecordData *src)
{
  dst->key = *key;
  FUN_00058694(dst->data.unk00, src->unk00);
  FUN_0004c644(dst->data.unk40, src->unk40);
  FUN_0004c644(dst->data.unk50, src->unk50);
  dst->data.unk60 = src->unk60;
  dst->data.unk64 = src->unk64;
  dst->data.unk68 = src->unk68;
  dst->data.unk6c = src->unk6c;
  dst->data.unk70 = src->unk70;
  dst->data.unk74 = src->unk74;
  dst->data.unk78 = src->unk78;
  dst->data.unk7c = src->unk7c;
  dst->data.unk80 = src->unk80;
  dst->data.unk84 = src->unk84;
  dst->data.unk88 = src->unk88;
  dst->data.unk8c = src->unk8c;
  dst->data.unk90 = src->unk90;
  dst->data.unk94 = src->unk94;
  dst->data.unk95 = src->unk95;
  dst->data.unk96 = src->unk96;
  dst->data.unk97 = src->unk97;
  dst->data.unk98 = src->unk98;
  return dst;
}
