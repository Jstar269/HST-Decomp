/* HSTMATCH module=EBOOT.BIN start=0x00113194 end=0x00113314 symbol=FUN_00113194 lang=c99 helpers=FUN_00112cc0@0x00112cc0-0x00112e10 */
/* Ghidra pseudocode (hstgen.py tag from the lane-fm7 near miss); corrected by an AI agent (Codex, gpt-6.3-astra): used SpriteHost and typed virtual bases and restored the two-argument digit constructor loop; exact match verified; names and types await human review. */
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


extern u8 DAT_002bc410;
extern u8 DAT_002d9210;
extern u8 DAT_0030779c;
extern u8 DAT_00307c80;
extern u8 DAT_00307c90;
extern u8 DAT_00307cd4;
extern u8 DAT_00307ce4;
extern u8 DAT_00307d40;
extern u8 DAT_00307d50;
extern u32 FUN_00056098();
extern u32 * FUN_000fbf84();
extern u32 * FUN_000fc00c();
extern u32 * FUN_000fc0a0();
extern u8 DAT_00307cf0;
extern u8 DAT_00307cfc;

static DigitPart * FUN_00112cc0(DigitPart *self,short in_charge)
{
  SpriteHost *host;
  int i;

  if (in_charge != 0) {
    host = &self->tail.base;
    self->host = host;
    FUN_000fc0a0(host);
    FUN_00056098(host->sub30);
    host->vtable = &DAT_0030779c;
    host->unk70 = 0;
    host->unk74 = -1;
    host->unk78 = 0x3f800000;
    host->unk7c = 0x3f800000;
    FUN_00056098(host->sub80);
    host->vtablec0 = &DAT_002d9210;
    FUN_000fc00c(host,&DAT_002bc410);
    FUN_000fbf84(host->sub80,&DAT_002bc410);
  }
  self->vtable7c = &DAT_00307cf0;
  self->host->vtable = &DAT_00307cfc;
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

DigitDisplay *FUN_00113194(DigitDisplay *self, short construct_bases)
{
  SpriteHost *host;

  if (construct_bases != 0) {
    host = &self->host;
    self->spritePart.host = host;
    self->digitPart.host = host;
    self->sprite = &self->spritePart;
    self->digits = &self->digitPart;
    FUN_000fc0a0(host);
    FUN_00056098(host->sub30);
    host->vtable = &DAT_0030779c;
    host->unk70 = 0;
    host->unk74 = -1;
    host->unk78 = 0x3f800000;
    host->unk7c = 0x3f800000;
    FUN_00056098(host->sub80);
    host->vtablec0 = &DAT_002d9210;
    FUN_000fc00c(host,&DAT_002bc410);
    FUN_000fbf84(host->sub80,&DAT_002bc410);
    SpritePart *part = &self->spritePart;
    part->vtable = &DAT_00307d40;
    part->host->vtable = &DAT_00307d50;
    part->host->unkd0 = (int)&part->delta - (int)part->host;
    FUN_00112cc0(&self->digitPart, 0);
  }
  self->vtable = &DAT_00307c80;
  self->sprite->vtable = &DAT_00307cd4;
  self->sprite->host->vtable = &DAT_00307c90;
  self->digits->vtable7c = &DAT_00307ce4;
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
