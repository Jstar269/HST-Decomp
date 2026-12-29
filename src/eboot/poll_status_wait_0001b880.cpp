/* HSTMATCH module=EBOOT.BIN start=0x0001b880 end=0x0001b918 symbol=FUN_0001b880 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the polled object and status word; exact match verified; names and types await human review. */
#include "hst/member_session.h"

/* Release the member session in mode 11 while waiting for status bit 0x20. */
extern "C" int FUN_002b7cf8();
extern "C" void FUN_0001b918(char *msg);
extern "C" int FUN_000464ec();
extern "C" void FUN_000bb190(void *obj);
extern "C" void FUN_002b7958(int us);
extern "C" char DAT_002cfb08[];
extern "C" MemberSession *DAT_00338ac4;

extern "C" void FUN_0001b880(void)
{
  while ((FUN_002b7cf8() & 0x20) == 0) {
    FUN_0001b918(DAT_002cfb08);
    if (FUN_000464ec() != 0) {
      MemberSession *p = DAT_00338ac4;
      if (p != 0 && p->mode == 11) {
        FUN_000bb190(p);
      }
    }
    FUN_002b7958(1000000);
  }
  FUN_002b7958(100);
}
