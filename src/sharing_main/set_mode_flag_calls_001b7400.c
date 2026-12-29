/* HSTMATCH module=hstp_trans_main.prx start=0x001b7400 end=0x001b7540 symbol=FUN_001b7400 lang=c99 */
/* Clone of src/eboot/set_mode_flag_calls_001a9e34.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s512a) corrected by an AI agent: Ghidra's goto structure rewritten as nested if/else (A != 0 && B == 0 outer, C == 0 && D != 0 inner, three call-pair copies), byte flags unsigned char; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/adhoc_net.h"

/* Singleton returned by FUN_001aa91c: only the flag bytes this function reads. */
typedef struct ModeFlags {
  char pad00[0x4d];
  u8 unk4d;   /* 0x4d */
  char pad4e[0x2a4 - 0x4e];
  u8 unk2a4;  /* 0x2a4 */
  char pad2a5[0x2b8 - 0x2a5];
  u8 unk2b8;  /* 0x2b8 */
} ModeFlags;

/* Screen object: the handles this function touches; each slot is a word. */
typedef struct ModeScreen {
  u32 unk00;                 /* 0x00 */
  char pad04[0x5c - 4];
  u32 unk5c;                 /* 0x5c passed to FUN_00105470 with 1 or 0 */
  char pad60[0x70 - 0x60];
  u32 unk70;                 /* 0x70 passed to FUN_00105470 with the same flag as unk5c */
  char pad74[0x3fc - 0x74];
  u32 unk3fc;                /* 0x3fc */
} ModeScreen;

extern AdhocNet *DAT_003e1e04;
extern void FUN_00105470();
extern void FUN_00108f54();
extern void FUN_001118ac();
extern ModeFlags *FUN_001aa91c();
extern void FUN_001b7540();
extern void FUN_001b7798();
extern void FUN_001b77d4();
extern void FUN_001b7810();
extern void FUN_001b7870();
extern void FUN_001b7a1c();
extern void FUN_001b7b24();
extern void FUN_001b7d3c();

/* Sets two handles to 1 or 0 from the mode flags, then runs the sub-updaters. */
void FUN_001b7400(ModeScreen *self)
{
  u32 *first;
  u32 *second;
  
  FUN_001aa91c();
  FUN_001118ac(self->unk3fc,0,2);
  FUN_00108f54(self->unk00,0);
  first = &self->unk5c;
  second = &self->unk70;
  if (FUN_001aa91c()->unk2a4 != 0 && FUN_001aa91c()->unk4d == 0) {
    if (DAT_003e1e04->unk178 == 0 && FUN_001aa91c()->unk2b8 != 0) {
      FUN_00105470(*first,1);
      FUN_00105470(*second,1);
    }
    else {
      FUN_00105470(*first,0);
      FUN_00105470(*second,0);
    }
  }
  else {
    FUN_00105470(*first,1);
    FUN_00105470(*second,1);
  }
  FUN_001b7540(self);
  FUN_001b7798(self);
  FUN_001b77d4(self);
  FUN_001b7b24(self);
  FUN_001b7810(self);
  FUN_001b7870(self);
  FUN_001b7a1c(self);
  FUN_001b7d3c(self);
}
