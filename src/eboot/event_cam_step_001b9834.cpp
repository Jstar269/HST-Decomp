/* HSTMATCH module=EBOOT.BIN start=0x001b9834 end=0x001b9b0c symbol=FUN_001b9834 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (starting from wip/FUN_001b9834_001b9834.cpp, lane km5); exact match verified; names and types await human review. */
#include "hst/event_cam.h"

extern EvCamHost *DAT_003415ac;
extern EvCamOut *DAT_003313c4;
extern EvCamPanel *DAT_00331b84;
extern EvCamPanel *DAT_00331b88;
extern "C" {
float FUN_0000c000(float);
void FUN_00049774(EvCam *);
void FUN_00049970(EvCamMat4 *, EvCam *);
void FUN_00049d34(EvCam *);
float FUN_00049da4(EvCam *);
float FUN_00049e68(EvCam *);
float FUN_00049ec4(EvCam *);
void FUN_00049fbc(EvCam *);
void FUN_0004a080(EvCam *);
void FUN_0005bc58(EvCamOut *);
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

extern "C" void FUN_001b9834(EvCamState *s)
{
  EvCamMat4 buf;
  EvCamOut *out;
  int paused;

  if (s->cam == 0)
    return;
  paused = 0;
  if (((*DAT_003415ac->sub->item)->flags & 3) == 0)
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
    FUN_00049774(s->cam);
  FUN_00049970(&buf, s->cam);
  FUN_00049d34(s->cam);
  DAT_003313c4->m0 = buf.r[3];
  DAT_003313c4->m1 = buf.r[2];
  DAT_003313c4->m2 = buf.r[1];
  float ang = FUN_00049da4(s->cam) * 57.29578f;
  out = DAT_003313c4;
  out->angle = ang;
  out->f214 = FUN_0000c000(out->angle * 0.008726646f);
  DAT_003313c4->f204 = FUN_00049e68(s->cam);
  DAT_003313c4->f208 = FUN_00049ec4(s->cam);
  FUN_00049fbc(s->cam);
  FUN_0004a080(s->cam);
  FUN_0005bc58(DAT_003313c4);
  if (paused) {
    ClearPanel(DAT_00331b84);
    ClearPanel(DAT_00331b88);
  }
}
