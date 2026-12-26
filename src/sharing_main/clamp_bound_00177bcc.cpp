/* HSTMATCH module=hstp_trans_main.prx start=0x00177bcc end=0x00177c3c symbol=FUN_00177bcc lang=c++ */
/* Clone of src/eboot/clamp_bound_0016ba08.cpp (hstclone.py tag c160307): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

extern int DAT_00387a3c;
extern int DAT_00387a40;
extern "C" int FUN_00177d4c();

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
  return v < lo ? lo : (hi < v ? hi : v);
}

extern "C" void FUN_00177bcc(u16 param_1)
{
  int iVar1 = FUN_00177d4c();
  *(u16 *)(iVar1 + 0x103a) = (u16)Clamp(param_1, DAT_00387a3c, DAT_00387a40);
}
