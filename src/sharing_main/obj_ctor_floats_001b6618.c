/* HSTMATCH module=hstp_trans_main.prx start=0x001b6618 end=0x001b66c4 symbol=FUN_001b6618 lang=c99 */
/* Clone of src/eboot/obj_ctor_floats_001a904c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a1/v0c) corrected by an AI agent: the four copied globals and the destination fields are float (lwc1/swc1); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

/* Size of the local buffer passed to FUN_0005c2f8 and FUN_0005c688. */
#define SCRATCH_SIZE 704

extern float DAT_002d3480;
extern float DAT_002d3484;
extern float DAT_002d3488;
extern float DAT_002d348c;
extern u8 DAT_003b2574;

/* Global object: four words at 0x1e0 are set below (0xbf800000 is the bit pattern of -1.0f). */
typedef struct GlobalObj {
  char pad00[0x1e0];
  u32 unk1e0;  /* 0x1e0 */
  u32 unk1e4;  /* 0x1e4 */
  u32 unk1e8;  /* 0x1e8 */
  u32 unk1ec;  /* 0x1ec */
} GlobalObj;

extern GlobalObj * DAT_003da704;
extern int FUN_0005c2f8();
extern int FUN_0005c688();
extern int FUN_0005c700();
extern void FUN_0005c8e0();

typedef struct O { unsigned int vt; int pad[3]; float a, b, c, d; } O;

O * FUN_001b6618(O *self)
{
  GlobalObj *global;
  u8 scratch [SCRATCH_SIZE];
  
  self->vt = (unsigned int)(&DAT_003b2574);
  self->a = DAT_002d3480;
  self->b = DAT_002d3484;
  self->c = DAT_002d3488;
  self->d = DAT_002d348c;
  FUN_0005c2f8(scratch);
  FUN_0005c700(DAT_003da704,scratch);
  global = DAT_003da704;
  DAT_003da704->unk1e0 = 0;
  global->unk1e4 = 0;
  global->unk1e8 = 0xbf800000;
  global->unk1ec = 0;
  FUN_0005c8e0(DAT_003da704);
  FUN_0005c688(scratch,0xffffffff);
  return self;
}
