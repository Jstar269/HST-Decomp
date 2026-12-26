/* HSTMATCH module=hstp_trans_main.prx start=0x001c7520 end=0x001c7828 symbol=FUN_001c7520 lang=c++ */
/* Reconstruction by an AI agent: port of event_cam_step_001b9834.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/event_cam.h"

extern EvCamHost *DAT_003ea8ec;
extern EvCamOut *DAT_003da704;
extern EvCamPanel *DAT_003daec4;
extern EvCamPanel *DAT_003daec8;
extern "C" {
extern const char DAT_002d0090[], DAT_002d005c[], DAT_002d0050[];
void FUN_001c7828(const char *, ...);
float FUN_0000c018(float);
void FUN_00049624(EvCam *);
void FUN_00049820(EvCamMat4 *, EvCam *);
void FUN_00049c14(EvCam *);
float FUN_00049cb4(EvCam *);
float FUN_00049da8(EvCam *);
float FUN_00049e34(EvCam *);
void FUN_00049f8c(EvCam *);
void FUN_0004a050(EvCam *);
void FUN_0005c8e0(EvCamOut *);
}

static inline EvCamFlags *GetSprite(EvCamHost2 *sub, int sprite_index)
{
  if (!(sprite_index >= 0 && sprite_index < sub->count)) {
    FUN_001c7828(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
    for (;;) {}
  }
  return sub->item[sprite_index];
}

static inline bool AllWithinLimit(EvCamData *d)
{
  int i;
  for (i = d->First(); i <= d->Last(); i++) {
    float v = d->ents[i].ref ? d->ents[i].ref->target->value : 0.0f;
    if (d->ents[i].limit < v)
      return false;
  }
  return true;
}

static inline bool AnyRunning(EvCamData *d)
{
  int i;
  for (i = d->First(); i <= d->Last(); i++) {
    if (d->ents[i].rate != 0.0f)
      return true;
  }
  return false;
}

static inline void ClearPanel(EvCamPanel *p)
{
  p->slot0c = 0;
  p->flag52 = 0;
}

extern "C" void FUN_001c7520(EvCamState *s)
{
  EvCamMat4 buf;
  EvCamOut *out;
  int paused;

  if (s->cam == 0)
    return;
  paused = 0;
  if ((GetSprite(DAT_003ea8ec->sub, 0)->flags & 3) == 0)
    paused = 1;
  if (!paused) {
    EvCamData *d = s->cam->data;
    if (AllWithinLimit(d) || !AnyRunning(d)) {
      s->done = 1;
      return;
    }
  }
  s->clock = s->clock + 1.0f;
  if (s->hold == 0 || s->clock < 60.0f)
    FUN_00049624(s->cam);
  FUN_00049820(&buf, s->cam);
  FUN_00049c14(s->cam);
  DAT_003da704->m0 = buf.r[3];
  DAT_003da704->m1 = buf.r[2];
  DAT_003da704->m2 = buf.r[1];
  float ang = FUN_00049cb4(s->cam) * 57.29578f;
  out = DAT_003da704;
  out->angle = ang;
  out->f214 = FUN_0000c018(out->angle * 0.008726646f);
  DAT_003da704->f204 = FUN_00049da8(s->cam);
  DAT_003da704->f208 = FUN_00049e34(s->cam);
  FUN_00049f8c(s->cam);
  FUN_0004a050(s->cam);
  FUN_0005c8e0(DAT_003da704);
  if (paused) {
    ClearPanel(DAT_003daec4);
    ClearPanel(DAT_003daec8);
  }
}
