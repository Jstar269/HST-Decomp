/* HSTMATCH module=hstp_trans_main.prx start=0x001c4c28 end=0x001c4dc0 symbol=FUN_001c4c28 lang=c++ */
/* Clone of src/eboot/step_pair_001b6f68.cpp (hstclone.py tag c071107): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): pass both embedded words by address; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (restructured from the near miss: float arguments 0.0f/0.03f, typed globals); exact match verified; names and types await human review. */
#include "hst/rule_obj.h"

#include "hst/chara_player.h"

#include "hst/play_flow.h"

extern "C" {
extern RuleObj *DAT_003e1e84;
extern CharaScene *DAT_003e19f0;
extern char DAT_003eaad8;
extern void FUN_000632dc(int);
extern int FUN_000e30f8(RuleObj *);
extern int FUN_000e3144(RuleObj *);
extern void FUN_001c0018(void *, int *);
extern void FUN_001c00d4(float, void *, int *);
extern void FUN_001c0ce8(void *, int);
extern void FUN_001c2280(void *, float, float);
extern void FUN_001c230c(void *);
extern void FUN_001c2404(void *, float, float);
extern int FUN_001c2444(void *);
extern void FUN_001c6408(void *);
extern void FUN_001c71e4(void *, void *, void *, void *);
}

extern "C" void FUN_001c4c28(SoundStep *self)
{
  if (DAT_003e1e84->unkb0 != 0 && DAT_003e19f0->unk40 != 7) {
    if (DAT_003e1e84->unka4 != 0 && DAT_003e1e84->unka4 != 1) {
      FUN_001c0ce8(&DAT_003eaad8, 0x99);
      if (self->unk54 >= 0) {
        FUN_001c0018(&DAT_003eaad8, &self->unk54);
        self->unk54 = -1;
      }
      self->unk80 = 3;
    }
    if (FUN_000e30f8(DAT_003e1e84) != 0) {
      FUN_001c2280(&DAT_003eaad8, 0.0f, 0.03f);
      if (self->unk78 == 0) {
        FUN_001c2404(&DAT_003eaad8, 0.0f, 0.03f);
      }
    }
  }
  if (FUN_001c2444(&DAT_003eaad8) == 0x25 && DAT_003e19f0->unk40 != 7) {
    FUN_001c230c(&DAT_003eaad8);
  }
  if (FUN_000e3144(DAT_003e1e84) != 0) {
    FUN_000632dc(3);
  }
  FUN_001c6408(self);
  FUN_001c00d4(0.5f, &DAT_003eaad8, &self->unk64);
  int out;
  int b;
  int *a;
  a = &self->unk40;
  b = self->unk44;
  FUN_001c71e4(&out, &self->unk3c, &b, &a);
}
