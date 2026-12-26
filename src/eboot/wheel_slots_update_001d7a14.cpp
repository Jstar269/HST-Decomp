/* HSTMATCH module=EBOOT.BIN start=0x001d7a14 end=0x001d7ed8 symbol=FUN_001d7a14 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/wheel_slots.h"

extern "C" {
void FUN_000ffb3c(Rect *, bool);
void FUN_000ffca4(Rect *);
float FUN_001d8054(Wheel *);
void FUN_001d7ed8(float t, Curve *c, Vec4 *out, const Vec4 *keys, unsigned count, unsigned stride);
}

static inline void SetWidth(Rect *r, short w) { r->x1 = w + r->x0; }
static inline void SetHeight(Rect *r, short h) { r->y1 = h + r->y0; }

static inline void Scale(Rect *r, float s)
{
  short cx = MidX(r);
  r->x0 = (short)(int)((float)cx + s * (float)(r->x0 - cx));
  r->x1 = (short)(int)((float)cx + s * (float)(r->x1 - cx));
  short cy = MidY(r);
  r->y0 = (short)(int)((float)cy + s * (float)(r->y0 - cy));
  r->y1 = (short)(int)((float)cy + s * (float)(r->y1 - cy));
}

static inline short LerpS(short a, short b, float t) { return (short)(int)((1.0f - t) * a + t * b); }

/* Moves the slots of the wheel along their closed curve; while the wheel turns, the slot that leaves or enters is
   shrunk and faded, and the two spare widgets show the entries that come next. */
extern "C" void FUN_001d7a14(Wheel *self, Rect **slots)
{
  int last = self->count - 1;
  for (int i = 0; i < self->count; i++) {
    if (self->state - 1 < 2u) {
      const float &frames = self->frames;
      float done = frames;
      float next = (float)(self->frame + 1);
      done = next > done ? done : next;
      float ratio = (float)(int)done / self->frames;
      if (i == 0 || (i == 1 && self->state == 2) || (i == last && self->state == 1)) {
        float k = i == 0 ? ratio : 1.0f - ratio;
        int alpha = (int)(128.0f * (1.0f - ratio));
        short h = LerpS(self->near.h, self->far.h, k);
        short w = LerpS(self->near.w, self->far.w, k);
        SetWidth(slots[i], w);
        SetHeight(slots[i], h);
        slots[i]->color = ((alpha & 0xff) << 24) | 0x808080;
      }
    }
    float t = self->offset + (float)self->cur;
    t += (float)i * FUN_001d8054(self);
    if (t >= 6.0f)
      t -= 6.0f;
    Vec4 pos;
    FUN_001d7ed8(t, &self->curve, &pos, self->keys, 9, 1);
    float s = pos.w;
    pos.w = 1.0f;
    Scale(slots[i], s);
    CenterAt(slots[i], (short)(int)pos.x, (short)(int)pos.y);
  }
  if (self->state - 1 < 2u) {
    FUN_000ffb3c(self->next, false);
    int d = self->state == 2 ? 1 : -1;
    int n = self->first + (self->count + (self->cur + d)) % self->count;
    self->next->SetIndex(n);
    FUN_000ffca4(self->next);
    self->next->CopyBox(slots[self->state == 2 ? 1 : last]);
    FUN_000ffb3c(self->front, false);
    self->front->SetIndex(self->base + self->cur);
    FUN_000ffca4(self->front);
    self->front->CopyBox(slots[0]);
  }
}
