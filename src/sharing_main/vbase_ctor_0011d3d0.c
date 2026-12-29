/* HSTMATCH module=hstp_trans_main.prx start=0x0011d3d0 end=0x0011d550 symbol=FUN_0011d3d0 lang=c99 helpers=FUN_0011cc90@0x0011cc90-0x0011cde0 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): used SpriteHost and typed virtual bases and restored the two-argument digit constructor loop; exact match verified; names and types await human review. */
#include "hst/progress_digits.h"

typedef struct SpritePart {
  SpriteHost *host;
  const void *vtable;
  char pad08[8];
  int delta;
  char pad14[12];
} SpritePart;

/* A standalone digit object builds its host here. A derived object supplies
   the host and keeps the virtual base adjustment in its place. */
typedef struct DigitPart {
  SpriteHost *host;
  int first, stride, count;
  int values[PROGRESS_DIGITS_MAX];
  u8 unk4c[PROGRESS_DIGITS_MAX];
  u8 unk5b[PROGRESS_DIGITS_MAX];
  u8 unk6a[PROGRESS_DIGITS_MAX];
  char pad79[3];
  const void *vtable7c;
  union {
    SpriteHost base;
    int delta;
  } tail;
} DigitPart;

typedef struct DigitDisplay {
  SpritePart *sprite;
  DigitPart *digits;
  const void *vtable;
  int unk0c, unk10, unk14, unk18, unk1c, unk20;
  char pad24[12];
  SpriteHost host;
  char pad104[12];
  SpritePart spritePart;
  DigitPart digitPart;
} DigitDisplay;


extern u8 DAT_002cc260;
extern u8 DAT_0037ffe4;
extern u8 DAT_003b0a68;
extern u8 DAT_003b0f4c;
extern u8 DAT_003b0f5c;
extern u8 DAT_003b0fa0;
extern u8 DAT_003b0fb0;
extern u8 DAT_003b100c;
extern u8 DAT_003b101c;
extern u32 FUN_00056cac();
extern u32 * FUN_001016c0();
extern u32 * FUN_00101748();
extern u32 * FUN_001017dc();
extern u8 DAT_003b0fbc;
extern u8 DAT_003b0fc8;

static DigitPart * FUN_0011cc90(DigitPart *self,short in_charge)
{
  SpriteHost *host;
  int i;

  if (in_charge != 0) {
    host = &self->tail.base;
    self->host = host;
    FUN_001017dc(host);
    FUN_00056cac(host->sub30);
    host->vtable = &DAT_003b0a68;
    host->unk70 = 0;
    host->unk74 = -1;
    host->unk78 = 0x3f800000;
    host->unk7c = 0x3f800000;
    FUN_00056cac(host->sub80);
    host->vtablec0 = &DAT_0037ffe4;
    FUN_00101748(host,&DAT_002cc260);
    FUN_001016c0(host->sub80,&DAT_002cc260);
  }
  self->vtable7c = &DAT_003b0fbc;
  self->host->vtable = &DAT_003b0fc8;
  self->host->unkd0 = (int)&self->tail.base - (int)self->host;
  self->first = 0;
  self->stride = 0;
  self->count = 0;
  for (i = 0; i < PROGRESS_DIGITS_MAX; i++) {
    self->values[i] = PROGRESS_DIGIT_UNSET;
    self->unk4c[i] = 1;
    self->unk5b[i] = 0;
    self->unk6a[i] = 0;
  }
  return self;
}

DigitDisplay *FUN_0011d3d0(DigitDisplay *self, short construct_bases)
{
  SpriteHost *host;

  if (construct_bases != 0) {
    host = &self->host;
    self->spritePart.host = host;
    self->digitPart.host = host;
    self->sprite = &self->spritePart;
    self->digits = &self->digitPart;
    FUN_001017dc(host);
    FUN_00056cac(host->sub30);
    host->vtable = &DAT_003b0a68;
    host->unk70 = 0;
    host->unk74 = -1;
    host->unk78 = 0x3f800000;
    host->unk7c = 0x3f800000;
    FUN_00056cac(host->sub80);
    host->vtablec0 = &DAT_0037ffe4;
    FUN_00101748(host,&DAT_002cc260);
    FUN_001016c0(host->sub80,&DAT_002cc260);
    SpritePart *part = &self->spritePart;
    part->vtable = &DAT_003b100c;
    part->host->vtable = &DAT_003b101c;
    part->host->unkd0 = (int)&part->delta - (int)part->host;
    FUN_0011cc90(&self->digitPart, 0);
  }
  self->vtable = &DAT_003b0f4c;
  self->sprite->vtable = &DAT_003b0fa0;
  self->sprite->host->vtable = &DAT_003b0f5c;
  self->digits->vtable7c = &DAT_003b0fb0;
  self->sprite->host->unkd0 = (int)&self->host - (int)self->sprite->host;
  self->sprite->delta = (int)&self->spritePart - (int)self->sprite;
  self->digits->tail.delta = (int)&self->digitPart - (int)self->digits;
  self->unk0c = 0;
  self->unk14 = 0;
  self->unk18 = 0;
  self->unk1c = 0;
  self->unk20 = 0x42c80000;
  return self;
}
