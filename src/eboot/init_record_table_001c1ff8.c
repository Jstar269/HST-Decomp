/* HSTMATCH module=EBOOT.BIN start=0x001c1ff8 end=0x001c2118 symbol=FUN_001c1ff8 lang=c99 */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): the four slots filled by index, the cleared block of the last slot typed; exact match verified; names and types await human review. */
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
  char pad40[0x58 - 0x40];
  u8 unk58;
  u8 unk59;
  char pad5a[2];
  struct {
    char pad00[0x24];
    s16 unk24;
    char pad26[0x68 - 0x26];
    s16 unk68;
    s16 unk6a;
  } block;
  char padc8[0x120 - 0xc8];
} NameSlot;               /* size 0x120 */

typedef struct NameTable {
  u8 unk0;                /* 0x00 */
  u8 unk1;                /* 0x01 */
  u8 unk2;                /* 0x02 */
  u8 unk3;                /* 0x03 */
  char pad04[5];
  u8 unk9;                /* 0x09 */
  u8 unka;                /* 0x0a */
  char padb[5];
  u8 unk10;               /* 0x10 */
  char pad11[3];
  u8 unk14;               /* 0x14 */
  char pad15[0xe0 - 0x15];
  NameSlot slot[SLOT_COUNT]; /* 0xe0 */
} NameTable;


void FUN_001c1ff8(NameTable *self)
{
  int i;

  self->unk0 = 0;
  self->unk1 = 1;
  self->unk2 = 2;
  self->unk3 = 0;
  self->unk9 = 0;
  self->unka = 0;
  self->unk10 = 0;
  self->unk14 = 0;
  for (i = 0; i < SLOT_COUNT; i++) {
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
  }
  self->slot[3].unk58 = 0;
  self->slot[3].unk59 = 0;
  FUN_000114c0(&self->slot[3].block, 0, sizeof(self->slot[3].block));
  self->slot[3].block.unk68 = NO_VALUE_16;
  self->slot[3].block.unk6a = NO_VALUE_16;
  self->slot[3].block.unk24 = NO_VALUE_16;
  return;
}
