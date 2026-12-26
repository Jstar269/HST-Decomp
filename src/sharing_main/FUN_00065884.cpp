/* HSTMATCH module=hstp_trans_main.prx start=0x00065884 end=0x000658cc symbol=FUN_00065884 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: expressed virtual slot +0x0c as a C++ method call; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u8 DAT_003b0398;

struct V4
{
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
};

extern "C" int * FUN_00065884(int *param_1)
{
  *param_1 = (int)&DAT_003b0398;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  ((V4 *)param_1)->Slot1();
  return param_1;
}
