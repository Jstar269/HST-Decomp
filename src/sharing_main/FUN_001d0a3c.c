/* HSTMATCH module=hstp_trans_main.prx start=0x001d0a3c end=0x001d0b9c symbol=FUN_001d0a3c lang=c99 */
/* Clone of src/eboot/FUN_001c2714.c (hstclone.py tag dsn45): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): read the label set and update the typed panel and its position, and by an AI agent (Claude Code, claude-opus-5-6): write the position through the panel type; exact match verified; names and types await human review. */
#include "hst/vec.h"

#define HST_TEXT_BANK_SHARING
#include "hst/name_box_owner.h"

extern u8 DAT_00391ff0;
extern void FUN_0019709c(u32, const void *);
extern TextBank *FUN_001991d4(int);
extern void FUN_001dbf68(PanelData *, int, int);
extern u32 FUN_00238cf0(void *, int, int);

void FUN_001d0a3c(PanelData *self,int param_2,u32 param_3,u32 param_4,u32 param_5, const Float4 *param_6)
{
  TextBank *labels;
  const char *text;

  labels = FUN_001991d4(8);
  self->unk63 = 0;
  self->unk64 = 0;
  if (labels->loaded == 0) {
    text = TEXT_NOT_LOADED;
  }
  else if (labels->header->groupCount < 1) {
    text = TEXT_NO_GROUP;
  }
  else if ((param_2 < 0) || (param_2 >= labels->groups[0].count)) {
    text = TEXT_NO_INDEX;
  }
  else {
    text = labels->groups[0].strings[param_2];
  }
  self->text = (u8 *)text;
  self->unk6c = param_5;
  self->unk70 = 0;
  FUN_0019709c(self->unk20,&DAT_00391ff0);
  FUN_001dbf68(self,2,1);
  self->unk74 = 0xffffffff;
  self->unk78 = 0xffffffff;
  FUN_00238cf0(self->map34,0,param_2);
  self->unk74 = param_3;
  self->unk78 = param_4;
  {
    Float4 tmp;
    const Float4 *s;

    if (param_6 != 0) {
      s = param_6;
    } else {
      tmp.x = 0.0f;
      tmp.y = 0.0f;
      tmp.z = 0.0f;
      tmp.w = 0.0f;
      s = &tmp;
    }
    self->unk80 = s->x;
    self->unk84 = s->y;
    self->unk88 = s->z;
    self->unk8c = s->w;
  }
  return;
}
