/* HSTMATCH module=EBOOT.BIN start=0x0026a4b4 end=0x0026b25c symbol=FUN_0026a4b4 lang=c++ rodata=0x2ca904 */
/* Reconstruction by an AI agent from the disassembly (from the near miss of lane big-20261224; `c += rate * (target - c)` on a short closed it; matching idiom: #pragma opt_strength_reduction off keeps the index arithmetic in the loops); exact match verified; names and types await human review. */
#pragma opt_strength_reduction off
struct Rect {
  char pad[4];
  short x0;
  short y0;
  short x1;
  short y1;
  short W() const { return x1 - x0; }
};

static inline short Width(const Rect *r) { return r->x1 - r->x0; }
static inline short Height(const Rect *r) { return r->y1 - r->y0; }

struct Sub {
  virtual void v0(); virtual void v1(int);
  char pad[0xdc - 4];
  int sel;
  char pade0[8];
  unsigned char accepted;
  unsigned char unke9;
  unsigned char moved;
};

struct Mgr {
  virtual void v0(); virtual void v1(); virtual void v2();
};

struct Obj {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual int v8();
  char pad4[0x54 - 4];
  unsigned char unk54;
  unsigned char done;
  Sub *sub;
  int mode;
  int selected[11];
  int counter;
  int unk90[3];
  Rect *rects[6];
  short xs[6];
  short ys[6];
  float scales[6];
};

extern "C" {
extern void *DAT_003386c8;
extern void *DAT_0034a120;
extern char *DAT_002cfc8c;
extern unsigned char DAT_003417be;
extern int DAT_0034179c;
void FUN_00103128(Obj *);
void FUN_0026b25c(Obj *);
void FUN_0026b2f0(Obj *);
void FUN_0025336c(int, int);
void FUN_000ffca4(Rect *);
void FUN_000ffb3c(Rect *, int);
void FUN_00269ab0(Obj *, int);
void *FUN_001d9cc4(void *);
int FUN_002a17e0(void *);
Mgr *FUN_0008d994(void *);
void FUN_00103628(Mgr *, int);
void FUN_001b1c44(int *, int);
void FUN_000114c0(void *, int, int);
void FUN_0010b8cc(Sub *, int, int);
}

/* Moves a picture half of the way to the left edge of another. */
static inline void EaseTo(Rect *r, const Rect *t)
{
  short ox = r->x0;
  short nx = (short)((float)ox + 0.5f * (float)(t->x0 - ox));
  r->x0 = nx;
  r->x1 += nx - ox;
}

static inline short MidX(const Rect *r) { return (r->x0 + r->x1) / 2; }

/* Moves a picture so that its centre is at cx. */
static inline void SetCenter(Rect *s, short cx)
{
  int w = s->W();
  short nx = cx - w / 2;
  short ox = s->x0;
  short d = nx - ox;
  s->x0 = nx;
  s->x1 = s->x1 + d;
}

static inline void EaseCenter(Rect *r, short target)
{
  short c = MidX(r);
  c += 0.5f * (float)(target - c);
  SetCenter(r, c);
}

/* A 2-bit field of the settings. */
static inline bool Flag() { return ((int)DAT_002cfc8c[0x8b] << 26) >> 30 != 0; }

/* One frame of the menu: eases its six pictures to their places and sizes, and acts on the chosen entry. */
extern "C" void FUN_0026a4b4(Obj *self)
{
  int i;
  int sel;
  if (self->v8() == 0) return;
  FUN_00103128(self);
  sel = self->sub->sel;
  self->selected[self->mode] = sel;
  switch (self->mode) {
  case 0:
  case 2:
    FUN_0026b25c(self);
    break;
  case 1:
  case 3:
    FUN_0026b2f0(self);
    break;
  case 4:
    FUN_0025336c(2, sel);
    break;
  case 5:
    for (i = 0; i < 3; i++) {
      int j = i + 3;
      Rect *r;
      float scale;
      FUN_000ffca4(self->rects[j]);
      if (i == 0) {
        scale = 1.0f;
      } else {
        scale = 0.85f;
      }
      self->scales[j] = scale;
      r = self->rects[j];
      r->x0 = (short)(int)((float)(int)r->x0 * scale);
      r->x1 = (short)(int)((float)(int)r->x1 * scale);
      r->y0 = (short)(int)((float)(int)r->y0 * scale);
      r->y1 = (short)(int)((float)(int)r->y1 * scale);
      short y = self->ys[j];
      r = self->rects[j];
      {
        int size = Width(r);
        short x = self->xs[j] - size / 2;
        short old = r->x0;
        r->x0 = x;
        r->x1 += x - old;
        size = Height(r);
        y = y - size / 2;
        old = r->y0;
        r->y0 = y;
        r->y1 += y - old;
      }
    }
    EaseTo(self->rects[1], self->rects[0]);
    EaseTo(self->rects[2], self->rects[0]);
    if (self->rects[2]->x0 - self->rects[0]->x0 < 6) FUN_00269ab0(self, 6);
    break;
  case 6:
    EaseCenter(self->rects[4], self->xs[4]);
    FUN_000ffb3c(self->rects[4], 0);
    EaseCenter(self->rects[5], self->xs[5]);
    FUN_000ffb3c(self->rects[5], 0);
    if (self->xs[5] - MidX(self->rects[5]) < 6) FUN_00269ab0(self, 7);
    break;
  case 7:
    FUN_0025336c(3, sel);
    break;
  case 8:
    EaseTo(self->rects[4], self->rects[3]);
    EaseTo(self->rects[5], self->rects[3]);
    if (self->rects[5]->x0 - self->rects[3]->x0 < 6) FUN_00269ab0(self, 9);
    break;
  case 9:
    EaseCenter(self->rects[1], self->xs[1]);
    FUN_000ffb3c(self->rects[1], 0);
    EaseCenter(self->rects[2], self->xs[2]);
    FUN_000ffb3c(self->rects[2], 0);
    if (self->xs[2] - MidX(self->rects[2]) < 6) FUN_00269ab0(self, 4);
    break;
  case 10:
    if (FUN_002a17e0(FUN_001d9cc4(DAT_0034a120)) == 0) self->done = 1;
    break;
  }
  if (self->mode == 4 || self->mode == 7) {
    int base = self->mode == 4 ? 0 : 3;
    for (i = 0; i < 3; i++) {
      int j = i + base;
      Rect *r;
      float target;
      FUN_000ffca4(self->rects[j]);
      if (i == sel) {
        target = 1.0f;
      } else {
        target = 0.85f;
      }
      float scale = self->scales[j] + (target - self->scales[j]) * 0.7f;
      self->scales[j] = scale;
      r = self->rects[j];
      r->x0 = (short)(int)((float)(int)r->x0 * scale);
      r->x1 = (short)(int)((float)(int)r->x1 * scale);
      r->y0 = (short)(int)((float)(int)r->y0 * scale);
      r->y1 = (short)(int)((float)(int)r->y1 * scale);
      short y = self->ys[j];
      r = self->rects[j];
      {
        int size = Width(r);
        short x = self->xs[j] - size / 2;
        short old = r->x0;
        r->x0 = x;
        r->x1 += x - old;
        size = Height(r);
        y = y - size / 2;
        old = r->y0;
        r->y0 = y;
        r->y1 += y - old;
      }
    }
  }
  FUN_00103628(FUN_0008d994(DAT_003386c8), 0);
  FUN_0008d994(DAT_003386c8)->v2();
  if (self->sub->moved) FUN_001b1c44(&DAT_0034179c, 1);
  if (self->mode == 4 || self->mode == 7) {
    Sub *s = self->sub;
    if (!s->moved && s->accepted) {
      DAT_003417be = 0;
      switch (self->mode) {
      case 4:
        if (sel == 0) {
          FUN_001b1c44(&DAT_0034179c, 3);
          FUN_00269ab0(self, 5);
        } else if (sel == 1) {
          FUN_001b1c44(&DAT_0034179c, 3);
          FUN_00269ab0(self, 10);
          FUN_000ffb3c(self->rects[0], 1);
          FUN_000ffb3c(self->rects[2], 1);
          FUN_000ffb3c(self->rects[3], 1);
          FUN_000ffb3c(self->rects[4], 1);
          FUN_000ffb3c(self->rects[5], 1);
          self->sub->v1(1);
        } else if (sel == 2) {
          FUN_001b1c44(&DAT_0034179c, 3);
          self->done = 1;
          FUN_000ffb3c(self->rects[0], 1);
          FUN_000ffb3c(self->rects[1], 1);
          FUN_000ffb3c(self->rects[3], 1);
          FUN_000ffb3c(self->rects[4], 1);
          FUN_000ffb3c(self->rects[5], 1);
          self->sub->v1(1);
        }
        break;
      case 7:
        if (sel == 0) {
          FUN_001b1c44(&DAT_0034179c, 3);
          self->done = 1;
        } else if (sel == 1) {
          FUN_001b1c44(&DAT_0034179c, 3);
          self->done = 1;
          FUN_000ffb3c(self->rects[0], 1);
          FUN_000ffb3c(self->rects[1], 1);
          FUN_000ffb3c(self->rects[2], 1);
          FUN_000ffb3c(self->rects[3], 1);
          FUN_000ffb3c(self->rects[5], 1);
          self->sub->v1(1);
        } else if (sel == 2) {
          FUN_001b1c44(&DAT_0034179c, 3);
          self->done = 1;
          DAT_003417be = 1;
        }
        break;
      }
      self->sub->accepted = 0;
    } else if (!s->moved && (Flag() ^ 1)) {
      FUN_001b1c44(&DAT_0034179c, 4);
      FUN_000114c0(self->selected, 0, 0x2c);
      FUN_0010b8cc(self->sub, 0, 0);
      for (i = 0; i < 3; i++) {
        Rect *r;
        float scale;
        FUN_000ffca4(self->rects[i]);
        if (i == 0) {
          scale = 1.0f;
        } else {
          scale = 0.85f;
        }
        self->scales[i] = scale;
        r = self->rects[i];
        r->x0 = (short)(int)((float)(int)r->x0 * scale);
        r->x1 = (short)(int)((float)(int)r->x1 * scale);
        r->y0 = (short)(int)((float)(int)r->y0 * scale);
        r->y1 = (short)(int)((float)(int)r->y1 * scale);
        short y = self->ys[i];
        r = self->rects[i];
        {
          int size = Width(r);
          short x = self->xs[i] - size / 2;
          short old = r->x0;
          r->x0 = x;
          r->x1 += x - old;
          size = Height(r);
          y = y - size / 2;
          old = r->y0;
          r->y0 = y;
          r->y1 += y - old;
        }
      }
      switch (self->mode) {
      case 4:
        self->v7();
        break;
      case 7:
        FUN_00269ab0(self, 8);
        break;
      }
    }
  }
  self->counter++;
}
