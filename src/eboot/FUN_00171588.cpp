/* HSTMATCH module=EBOOT.BIN start=0x00171588 end=0x0017168c symbol=FUN_00171588 lang=c++ */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): used CharacterMenu callbacks, outfit and bonus fields and the Aityaku level table; exact match verified; names and types await human review. */
#include "hst/character_menu.h"
#include "hst/entry_records.h"
#include "hst/aityaku_table.h"

extern "C" int FUN_0024dd40(const AityakuTable *p, float f);
extern "C" void FUN_000d7d80(void *p);
extern "C" void FUN_002045e8(void *p, int a, int b, int c, int d, int e, int f, int g, int h);
extern "C" void FUN_000d8160(void *p, void *q);
extern "C" void FUN_000d7e30(void *p, int flag);
extern "C" void FUN_0017168c(void *self);
extern "C" AityakuTable *DAT_0034a77c;

extern "C" void FUN_00171588(CharacterMenu *self, int flag)
{
  int id = self->GetShown();
  int sub;
  if (id != CHARACTER_RANDOM && id != CHARACTER_EMPTY)
    sub = self->GetVoice(id);
  else
    sub = 0;
  unsigned short *q = self->outfit;
  MenuAbility *p = self->GetAbility(id);
  int h = FUN_0024dd40(DAT_0034a77c, p->level);
  Rec200 tmp;
  FUN_000d7d80(&tmp);
  FUN_002045e8(&tmp, id, q[0], q[1], q[2], q[3], sub, h, 0);
  FUN_000d8160(&tmp, self->bonus);
  if (flag != 0)
    FUN_0017168c(self);
  FUN_000d7e30(&tmp, -1);
}
