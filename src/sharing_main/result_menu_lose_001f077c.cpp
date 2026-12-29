/* HSTMATCH module=hstp_trans_main.prx start=0x001f077c end=0x001f0814 symbol=FUN_001f077c lang=c++ data=0x00393f38 */
/* Clone of src/eboot/result_menu_lose_001e2528.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x393f38-0x002ec04b) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/result_screen.h"

extern "C" void FUN_00109a44(void *a, const char *b, int c);
extern "C" void FUN_00108e6c(void *a, float x);
extern "C" void FUN_001090f4(void *a, int b);
extern "C" void FUN_00225e94(void *a, void *b, const void *c, int d);
extern "C" void FUN_00225f18(void *a, void *b, const void *c, int d);
extern "C" void FUN_00108f54(void *a, int b);
extern "C" void FUN_002267ac(void *a, void *b);
extern char DAT_00393b90[];
extern char DAT_002d8bfc[];

extern "C" void FUN_001f077c(ResultScreen *self)
{
  FUN_00109a44(self->lose_lay, "data/menu/result/result_rank/losebglay.lay", 0);
  FUN_00108e6c(self->lose_lay, 2800.0f);
  FUN_001090f4(self->lose_lay, -266);
  FUN_00225e94(&self->unk2510, self->lose_lay, DAT_00393b90, 1);
  FUN_00225f18(self->unk2514, &self->unk2510, DAT_002d8bfc, 1);
  FUN_00108f54(self->lose_lay, 1);
  FUN_002267ac(self->unk252c, self->unk2510);
}
