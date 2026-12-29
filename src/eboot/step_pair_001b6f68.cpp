/* HSTMATCH module=EBOOT.BIN start=0x001b6f68 end=0x001b7100 symbol=FUN_001b6f68 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (restructured from the near miss wip/draft_001b6f68.c: float arguments 0.0f/0.03f, typed globals); corrected by an AI agent (Codex, gpt-6.3-astra): pass both embedded words by address; exact match verified; names and types await human review. */
#include "hst/rule_obj.h"

#include "hst/chara_player.h"

#include "hst/play_flow.h"

extern "C" {
extern RuleObj *DAT_00338b44;
extern CharaScene *DAT_003386b0;
extern char DAT_0034179c;
extern void FUN_000623f0(int);
extern int FUN_000def0c(RuleObj *);
extern int FUN_000def58(RuleObj *);
extern void FUN_001b1f84(void *, int *);
extern void FUN_001b2040(float, void *, int *);
extern void FUN_001b2bb8(void *, int);
extern void FUN_001b413c(void *, float, float);
extern void FUN_001b41c8(void *);
extern void FUN_001b4418(void *, float, float);
extern int FUN_001b4458(void *);
extern void FUN_001b871c(void *);
extern void FUN_001b94f8(void *, void *, void *, void *);
}

extern "C" void FUN_001b6f68(SoundStep *self)
{
  if (DAT_00338b44->unkb0 != 0 && DAT_003386b0->unk40 != 7) {
    if (DAT_00338b44->unka4 != 0 && DAT_00338b44->unka4 != 1) {
      FUN_001b2bb8(&DAT_0034179c, 0x99);
      if (self->unk54 >= 0) {
        FUN_001b1f84(&DAT_0034179c, &self->unk54);
        self->unk54 = -1;
      }
      self->unk80 = 3;
    }
    if (FUN_000def0c(DAT_00338b44) != 0) {
      FUN_001b413c(&DAT_0034179c, 0.0f, 0.03f);
      if (self->unk78 == 0) {
        FUN_001b4418(&DAT_0034179c, 0.0f, 0.03f);
      }
    }
  }
  if (FUN_001b4458(&DAT_0034179c) == 0x25 && DAT_003386b0->unk40 != 7) {
    FUN_001b41c8(&DAT_0034179c);
  }
  if (FUN_000def58(DAT_00338b44) != 0) {
    FUN_000623f0(3);
  }
  FUN_001b871c(self);
  FUN_001b2040(0.5f, &DAT_0034179c, &self->unk64);
  int out;
  int b;
  int *a;
  a = &self->unk40;
  b = self->unk44;
  FUN_001b94f8(&out, &self->unk3c, &b, &a);
}
