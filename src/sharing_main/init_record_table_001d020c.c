/* HSTMATCH module=hstp_trans_main.prx start=0x001d020c end=0x001d0330 symbol=FUN_001d020c lang=c99 */
/* Reconstruction by an AI agent: port of init_record_table_001c1ff8.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void *FUN_000114c0();

#define SLOT_COUNT 4
#define NO_VALUE_16 (-1)

/* One 0x120-byte slot; only the leading fields are initialised here. */
typedef struct NameSlot {
  u8 unk0;                /* 0x00 */
  u8 unk1;                /* 0x01 */
  char pad02;
  u8 unk3;                /* 0x03 */
  char name[13];          /* 0x04 UTF-8 default name */
  char pad11[0x14];
  u8 unk25;               /* 0x25 */
  u8 unk26;               /* 0x26 */
  u8 unk27;               /* 0x27 */
  u8 unk28;               /* 0x28 */
  char pad29[3];
  int unk2c;              /* 0x2c -1 when unset */
  int unk30;              /* 0x30 -1 when unset */
  int unk34;              /* 0x34 bit pattern of 5.0f */
  u8 unk38;               /* 0x38 */
  u8 unk39;               /* 0x39 */
  char pad3a[2];
  int unk3c;              /* 0x3c */
  char pad40[0x120 - 0x40];
} NameSlot;               /* size 0x120 */

typedef struct NameTable {
  u8 unk0;                /* 0x00 */
  u8 unk1;                /* 0x01 */
  u8 unk2;                /* 0x02 */
  u8 unk3;                /* 0x03 */
  char pad04[2];
  u8 unk6;
  char pad07[2];
  u8 unk9;                /* 0x09 */
  u8 unka;                /* 0x0a */
  char padb[5];
  u8 unk10;               /* 0x10 */
  char pad11[3];
  u8 unk14;               /* 0x14 */
  char pad15[0xe0 - 0x15];
  NameSlot slot[SLOT_COUNT]; /* 0xe0 */
} NameTable;

/* Fields that follow the slot array's first three entries in the same object. */
typedef struct NameTableTail {
  char pad00[0x498];
  u8 unk498;              /* 0x498 */
  u8 unk499;              /* 0x499 */
  char pad49a[2];
  struct {
    char pad00[0x24];
    s16 unk24;
    char pad26[0x68 - 0x26];
    s16 unk68;
    s16 unk6a;
  } block;               /* 0x49c cleared block */
} NameTableTail;

void FUN_001d020c(NameTable *self)
{
  int i;
  NameTableTail *tail = (NameTableTail *)self;

  self->unk0 = 0;
  self->unk1 = 1;
  self->unk2 = 2;
  self->unk3 = 0;
  self->unk9 = 0;
  self->unka = 0;
  self->unk6 = 1;
  self->unk10 = 0;
  self->unk14 = 0;
  i = 0;
  do {
    self->slot[i].unk0 = 0;
    self->slot[i].unk3 = 0;
    self->slot[i].unk1 = 0;
    self->slot[i].unk25 = 0;
    self->slot[i].unk26 = 0;
    self->slot[i].unk27 = 0;
    self->slot[i].unk28 = 0;
    self->slot[i].unk2c = -1;
    self->slot[i].unk30 = -1;
    self->slot[i].unk34 = 0x40a00000;
    self->slot[i].unk38 = 10;
    self->slot[i].unk39 = 0;
    self->slot[i].unk3c = 0;
    /* default name: UTF-8 bytes of a 4-character string, then 'P' */
    self->slot[i].name[0] = 0xe3;
    self->slot[i].name[1] = 0x81;
    self->slot[i].name[2] = 0xbf;
    self->slot[i].name[3] = 0xe3;
    self->slot[i].name[4] = 0x82;
    self->slot[i].name[5] = 0x93;
    self->slot[i].name[6] = 0xe3;
    self->slot[i].name[7] = 0x83;
    self->slot[i].name[8] = 0x86;
    self->slot[i].name[9] = 0xe3;
    self->slot[i].name[10] = 0x83;
    self->slot[i].name[11] = 0x8b;
    self->slot[i].name[12] = 0x50;
    ++i;
  } while (i < SLOT_COUNT);
  tail->unk498 = 0;
  tail->unk499 = 0;
  FUN_000114c0(&tail->block, 0, sizeof(tail->block));
  tail->block.unk68 = NO_VALUE_16;
  tail->block.unk6a = NO_VALUE_16;
  tail->block.unk24 = NO_VALUE_16;
  return;
}
