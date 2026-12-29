/* HSTMATCH module=hstp_trans_main.prx start=0x002929dc end=0x00292bf8 symbol=FUN_002929dc lang=c99 */
/* Clone of src/eboot/FUN_002815c4_002815c4.c (hstclone.py tag u4r4s), from Ghidra pseudocode (hstgen.py tag gen-a1/v0c), corrected by an AI agent (Codex, gpt-6.3-astra): shared the typed initialization of both slot records and their UTF-8 defaults; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_block.h"

/* Name source object: nested tables from which a default name string is chosen. */
typedef struct NameEntry {
  char pad00[0xc];
  u8 *text;               /* 0x0c */
} NameEntry;
typedef struct NameTable {
  NameEntry *entries;     /* 0x00 */
  int count;              /* 0x04 */
} NameTable;
typedef struct NameCount {
  char pad00[8];
  int count;              /* 0x08 */
} NameCount;
typedef struct NameSource {
  char pad00[4];
  int unk4;               /* 0x04, zero when there is no name data */
  NameCount *unk8;        /* 0x08 */
  NameTable *unkc;        /* 0x0c */
} NameSource;

extern u8 DAT_002d10cc;
extern u8 DAT_002d10d0;
extern u8 DAT_002d10d4;
extern void FUN_000133f4();
extern u32 FUN_0001342c();
extern u32 * FUN_000149a8();
extern NameSource * FUN_001991d4();
extern int FUN_002c7698();

static inline void InitSlotRecord(SlotRec *rec)
{
  rec->unk00 = 0;
  rec->unk03 = 0;
  rec->unk01 = 0;
  rec->unk25 = 0;
  rec->unk26 = 0;
  rec->unk27 = 0;
  rec->unk28 = 0;
  rec->unk2c = SLOT_ID_NONE;
  rec->unk30 = SLOT_ID_NONE;
  rec->unk34 = SLOT_REC_DEFAULT_SCALE;
  rec->unk38 = 10;
  rec->unk39 = 0;
  rec->unk3c = 0;
  /* Default UTF-8 name, followed by the letter P. */
  rec->name[0] = (signed char)0xe3;
  rec->name[1] = (signed char)0x81;
  rec->name[2] = (signed char)0xbf;
  rec->name[3] = (signed char)0xe3;
  rec->name[4] = (signed char)0x82;
  rec->name[5] = (signed char)0x93;
  rec->name[6] = (signed char)0xe3;
  rec->name[7] = (signed char)0x83;
  rec->name[8] = (signed char)0x86;
  rec->name[9] = (signed char)0xe3;
  rec->name[10] = (signed char)0x83;
  rec->name[11] = (signed char)0x8b;
  rec->name[12] = 0x50;
}

void FUN_002929dc(SlotBlockOwner *self)
{
  NameSource *src;
  u32 seed;
  u8 *text;

  InitSlotRecord(&self->block.slots[1].rec);
  InitSlotRecord(&self->block.slots[2].rec);
  self->block.slots[1].rec.unk25 = 1;
  self->block.slots[2].rec.unk25 = 1;
  self->block.slots[1].rec.unk00 = 1;
  self->block.slots[2].rec.unk00 = 1;
  src = FUN_001991d4(0x13);
  if (src->unk4 == 0) {
    text = &DAT_002d10d4;
  }
  else if (src->unk8->count < 1) {
    text = &DAT_002d10d0;
  }
  else if (src->unkc->count < 4) {
    text = &DAT_002d10cc;
  }
  else {
    text = src->unkc->entries->text;
  }
  FUN_000149a8(self->block.slots[1].rec.name,text);
  if (src->unk4 == 0) {
    text = &DAT_002d10d4;
  }
  else if (src->unk8->count < 1) {
    text = &DAT_002d10d0;
  }
  else if (src->unkc->count < 4) {
    text = &DAT_002d10cc;
  }
  else {
    text = src->unkc->entries->text;
  }
  FUN_000149a8(self->block.slots[2].rec.name,text);
  seed = FUN_002c7698();
  FUN_000133f4(seed);
  seed = FUN_0001342c();
  self->block.slots[1].rec.unk3c = seed;
  seed = FUN_0001342c();
  self->block.slots[2].rec.unk3c = seed;
}
