/* HSTMATCH module=EBOOT.BIN start=0x001c2714 end=0x001c2874 symbol=FUN_001c2714 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): read the label set and update the typed panel and its position, and by an AI agent (Claude Code, claude-opus-5-6): write the position through the panel type; exact match verified; names and types await human review. */
#include "hst/vec.h"

#include "hst/name_box_owner.h"

extern u8 DAT_002ea308;
extern void FUN_0018a950(u32, const void *);
extern TextBank *FUN_0018c9f4(int);
extern void FUN_001cd88c(PanelData *, int, int);
extern u32 FUN_0022977c(void *, int, int);

void FUN_001c2714(PanelData *self,int param_2,u32 param_3,u32 param_4,u32 param_5, const Float4 *param_6)
{
  TextBank *labels;
  const char *text;

  labels = FUN_0018c9f4(8);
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
  FUN_0018a950(self->unk20,&DAT_002ea308);
  FUN_001cd88c(self,2,1);
  self->unk74 = 0xffffffff;
  self->unk78 = 0xffffffff;
  FUN_0022977c(self->map34,0,param_2);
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
