/* HSTMATCH module=hstp_trans_main.prx start=0x00064ad8 end=0x00064bcc symbol=FUN_00064ad8 lang=c99 */
/* Clone of src/eboot/setup_transform_00063c14.c (hstclone.py tag c24op1b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/*
  Same shape as setup_transform_00063b20.c: the object pointer is a type-converted local (deferring its
  callee-saved copy past the parameter copies) and the parameters are declared int,int,float, which is
  register-identical to int,float,int under EABI but orders the prologue moves as retail does.
*/
#include "hst/types.h"
typedef struct { float x; float y; float z; float w; } Vec4;
typedef struct { u32 x; u32 y; u32 z; u32 w; } UInt4;
extern int FUN_000648d0(void);
extern void FUN_00064418(Vec4 *, int);
extern Vec4 FUN_0004c898(const Vec4 *);
extern void FUN_00051d40(u32, int);
void FUN_00064ad8(int param_1, int param_3, float param_2)
{
  unsigned int self = (unsigned int)param_1;
  Vec4 transformed;
  UInt4 identity;
  Vec4 input;
  Vec4 *source;
  identity.x = 0x3f800000;
  identity.y = 0x3f800000;
  identity.z = 0x3f800000;
  identity.w = 0x3f800000;
  if (FUN_000648d0() != 0) {
    source = (Vec4 *)&identity;
  } else {
    FUN_00064418(&input, self);
    source = &input;
  }
  transformed = FUN_0004c898(source);
  *(float *)(self + 0x20) = transformed.x;
  *(float *)(self + 0x24) = transformed.y;
  *(float *)(self + 0x28) = transformed.z;
  *(float *)(self + 0x2c) = transformed.w;
  *(u32 *)(self + 0x30) = 0x3f800000;
  *(u32 *)(self + 0x34) = 0x3f800000;
  *(u32 *)(self + 0x38) = 0x3f800000;
  *(u32 *)(self + 0x3c) = 0;
  *(float *)(self + 8) = (float)param_3;
  *(float *)(self + 0xc) = (float)param_3;
  *(u32 *)(self + 0x10) = 0xbf800000;
  FUN_00051d40(*(u32 *)(self + 4), 0);
  *(unsigned char *)(self + 0x40) = 0;
  *(unsigned char *)(self + 0x41) = 0;
  *(u32 *)(self + 0x44) = 0x457a0000;
  *(unsigned char *)(self + 0x50) = 0;
  *(unsigned char *)(self + 0x51) = 0;
  *(unsigned char *)(self + 0x52) = 1;
  *(unsigned char *)(self + 0x53) = 1;
  *(float *)(self + 0x54) = param_2;
}
