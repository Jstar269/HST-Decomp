/* HSTMATCH module=hstp_trans_main.prx start=0x000bdcb0 end=0x000bdd24 symbol=FUN_000bdcb0 lang=c99 */
/* Clone of src/eboot/dtor_buffer_000ba96c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7) corrected by an AI agent: the free call takes the tested member (FUN_000009e4(param_1[2])); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u8 DAT_003b06b0;
extern void FUN_000009e4(u32);
extern void FUN_00000a00();

/* Buffer holder: owns one data block, plus fields cleared on teardown. */
typedef struct BufferHolder {
  const void *vtable;    /* 0x00 */
  u32 unk4;              /* 0x04 */
  u32 data;              /* 0x08 pointer to the owned block, freed on teardown */
  u32 unkc;              /* 0x0c */
  u8 unk10;              /* 0x10 */
} BufferHolder;

/* Deleting destructor: frees the owned block, clears the fields, frees the object when the flag is positive. */
BufferHolder * FUN_000bdcb0(BufferHolder *self,short delete_flag)
{
  if (self != 0) {
    self->vtable = &DAT_003b06b0;
    if (self->data != 0) {
      FUN_000009e4(self->data);
      self->data = 0;
    }
    self->unk4 = 0;
    self->unkc = 0;
    self->unk10 = 0;
    if (0 < delete_flag) {
      FUN_00000a00(self);
    }
  }
  return self;
}
