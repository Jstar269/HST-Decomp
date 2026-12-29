/* HSTMATCH module=hstp_trans_main.prx start=0x001244f0 end=0x00124590 symbol=FUN_001244f0 lang=c++ */
/* Clone of src/eboot/release_members_loop_0011931c.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7) corrected by an AI agent: loop index declared before the member pointer (s-register order); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/banner_screen.h"

extern "C" {
extern int * FUN_00125c58(...);
extern int * FUN_00126798(...);
}
struct VirtualDtorObj { virtual ~VirtualDtorObj(); };

/* Delete every banner and release the two helper objects, clearing each pointer. */
extern "C" void FUN_001244f0(BannerScreen *self)
{
  int i;
  VirtualDtorObj *banner;
  void *helper;

  i = 0;
  do {
    banner = (VirtualDtorObj *)self->banners[i];
    if (banner != (VirtualDtorObj *)0x0) {
      delete banner;
      self->banners[i] = 0;
    }
    i = i + 1;
  } while (i < BANNER_COUNT);
  if (self->unk3c != 0) {
    FUN_00125c58(self->unk3c,1);
    self->unk3c = 0;
  }
  helper = self->unk40;
  if (helper != 0) {
    FUN_00126798(helper,1);
    self->unk40 = 0;
  }
}
