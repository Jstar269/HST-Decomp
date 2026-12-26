/* HSTMATCH module=hstp_trans_main.prx start=0x0029a220 end=0x0029a28c symbol=FUN_0029a220 lang=c++ */
/* Clone of src/eboot/virtual_pointer_adjust_00288a84.cpp (hstclone.py tag u5cr3s): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Interface {
  virtual int m0(); virtual int m1(); virtual int m2(); virtual int m3();
  virtual int m4(); virtual int m5(); virtual int m6(); virtual int m7();
  virtual int m8(); virtual int m9(); virtual int m10(); virtual int m11();
};
extern "C" int *FUN_0029a220(int *param_1)
{
  int result;
  bool match;
  result = ((Interface *)param_1)->m11();
  match = result == 2;
  if (!match) {
    result = ((Interface *)param_1)->m11();
    match = result == 3;
  }
  if (match) {
    if (param_1 != (int *)0) param_1 = (int *)((char *)param_1 - 0xe0);
  } else {
    return (int *)0;
  }
  return param_1;
}