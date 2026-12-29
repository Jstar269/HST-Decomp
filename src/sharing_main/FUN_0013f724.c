/* HSTMATCH module=hstp_trans_main.prx start=0x0013f724 end=0x0013f85c symbol=FUN_0013f724 lang=c99 rodata=0x002d1a00 */
/* Clone of src/eboot/FUN_001340d8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_0013f85c();
extern void FUN_0013fa60();
extern void FUN_0013fb94();
extern void FUN_00140468();
extern void FUN_00140e28();
extern void FUN_001416cc();
extern void FUN_00142074();
extern void FUN_001421a8();
extern void FUN_001422dc();
extern void FUN_001424e0();
extern void FUN_00142614();
extern void FUN_00142748();
extern void FUN_0014294c();
extern void FUN_00142954();
extern void FUN_00142a88();
extern void FUN_00142bbc();

/* Owner object: the current state id at +0x1364 selects the per-state handler. */
typedef struct StateOwner {
  char pad00[0x1364];
  u32 state;          /* 0x1364 */
} StateOwner;

/* Runs the handler for the owner's current state; states 0, 10, 11, 12 and 19 have none. Handler 16 takes no argument. */
void FUN_0013f724(StateOwner *owner)
{
  switch(owner->state) {
  case 0:
  case 10:
  case 0xb:
  case 0xc:
  case 0x13:
    break;
  case 1:
    FUN_0013f85c(owner);
    break;
  case 2:
    FUN_0013fa60(owner);
    break;
  case 3:
    FUN_0013fb94(owner);
    break;
  case 4:
    FUN_00140468(owner);
    break;
  case 5:
    FUN_00140e28(owner);
    break;
  case 6:
    FUN_001416cc(owner);
    break;
  case 7:
    FUN_00142074(owner);
    break;
  case 8:
    FUN_001421a8(owner);
    break;
  case 9:
    FUN_001422dc(owner);
    break;
  case 0xd:
    FUN_001424e0(owner);
    break;
  case 0xe:
    FUN_00142614(owner);
    break;
  case 0xf:
    FUN_00142748(owner);
    break;
  case 0x10:
    FUN_0014294c();
    break;
  case 0x11:
    FUN_00142954(owner);
    break;
  case 0x12:
    FUN_00142a88(owner);
    break;
  case 0x14:
    FUN_00142bbc(owner);
    break;
  }
}
