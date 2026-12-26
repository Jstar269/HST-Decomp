/* HSTMATCH module=hstp_trans_main.prx start=0x0027b430 end=0x0027c1d8 symbol=FUN_0027b430 lang=c++ rodata=0x002daec4 */
/* Reconstruction by an AI agent: port of menu_update_0026a4b4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/menu_update_0026a4b4.cpp. */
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
extern void *DAT_003e1a08;
extern void *DAT_003f3458;
extern char *DAT_003751d4;
extern unsigned char DAT_003eaaf6;
extern int DAT_003eaad8;
void FUN_00108a2c(Obj *);
void FUN_0027c1d8(Obj *);
void FUN_0027c26c(Obj *);
void FUN_002636c0(int, int);
void FUN_001055d8(Rect *);
void FUN_00105470(Rect *, int);
void FUN_0027aa2c(Obj *, int);
void *FUN_001e7d7c(void *);
int FUN_002b0bec(void *);
Mgr *FUN_0008f170(void *);
void FUN_00108f54(Mgr *, int);
void FUN_001bfc3c(int *, int);
void FUN_000114c0(void *, int, int);
void FUN_00111aa4(Sub *, int, int);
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
static inline bool Flag() { return ((int)DAT_003751d4[0x8b] << 26) >> 30 != 0; }

/* One frame of the menu: eases its six pictures to their places and sizes, and acts on the chosen entry. */
extern "C" void FUN_0027b430(Obj *self)
{
  int i;
  int sel;
  if (self->v8() == 0) return;
  FUN_00108a2c(self);
  sel = self->sub->sel;
  self->selected[self->mode] = sel;
  switch (self->mode) {
  case 0:
  case 2:
    FUN_0027c1d8(self);
    break;
  case 1:
  case 3:
    FUN_0027c26c(self);
    break;
  case 4:
    FUN_002636c0(2, sel);
    break;
  case 5:
    for (i = 0; i < 3; i++) {
      int j = i + 3;
      Rect *r;
      float scale;
      FUN_001055d8(self->rects[j]);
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
    if (self->rects[2]->x0 - self->rects[0]->x0 < 6) FUN_0027aa2c(self, 6);
    break;
  case 6:
    EaseCenter(self->rects[4], self->xs[4]);
    FUN_00105470(self->rects[4], 0);
    EaseCenter(self->rects[5], self->xs[5]);
    FUN_00105470(self->rects[5], 0);
    if (self->xs[5] - MidX(self->rects[5]) < 6) FUN_0027aa2c(self, 7);
    break;
  case 7:
    FUN_002636c0(3, sel);
    break;
  case 8:
    EaseTo(self->rects[4], self->rects[3]);
    EaseTo(self->rects[5], self->rects[3]);
    if (self->rects[5]->x0 - self->rects[3]->x0 < 6) FUN_0027aa2c(self, 9);
    break;
  case 9:
    EaseCenter(self->rects[1], self->xs[1]);
    FUN_00105470(self->rects[1], 0);
    EaseCenter(self->rects[2], self->xs[2]);
    FUN_00105470(self->rects[2], 0);
    if (self->xs[2] - MidX(self->rects[2]) < 6) FUN_0027aa2c(self, 4);
    break;
  case 10:
    if (FUN_002b0bec(FUN_001e7d7c(DAT_003f3458)) == 0) self->done = 1;
    break;
  }
  if (self->mode == 4 || self->mode == 7) {
    int base = self->mode == 4 ? 0 : 3;
    for (i = 0; i < 3; i++) {
      int j = i + base;
      Rect *r;
      float target;
      FUN_001055d8(self->rects[j]);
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
  FUN_00108f54(FUN_0008f170(DAT_003e1a08), 0);
  FUN_0008f170(DAT_003e1a08)->v2();
  if (self->sub->moved) FUN_001bfc3c(&DAT_003eaad8, 1);
  if (self->mode == 4 || self->mode == 7) {
    Sub *s = self->sub;
    if (!s->moved && s->accepted) {
      DAT_003eaaf6 = 0;
      switch (self->mode) {
      case 4:
        if (sel == 0) {
          FUN_001bfc3c(&DAT_003eaad8, 3);
          FUN_0027aa2c(self, 5);
        } else if (sel == 1) {
          FUN_001bfc3c(&DAT_003eaad8, 3);
          FUN_0027aa2c(self, 10);
          FUN_00105470(self->rects[0], 1);
          FUN_00105470(self->rects[2], 1);
          FUN_00105470(self->rects[3], 1);
          FUN_00105470(self->rects[4], 1);
          FUN_00105470(self->rects[5], 1);
          self->sub->v1(1);
        } else if (sel == 2) {
          FUN_001bfc3c(&DAT_003eaad8, 3);
          self->done = 1;
          FUN_00105470(self->rects[0], 1);
          FUN_00105470(self->rects[1], 1);
          FUN_00105470(self->rects[3], 1);
          FUN_00105470(self->rects[4], 1);
          FUN_00105470(self->rects[5], 1);
          self->sub->v1(1);
        }
        break;
      case 7:
        if (sel == 0) {
          FUN_001bfc3c(&DAT_003eaad8, 3);
          self->done = 1;
        } else if (sel == 1) {
          FUN_001bfc3c(&DAT_003eaad8, 3);
          self->done = 1;
          FUN_00105470(self->rects[0], 1);
          FUN_00105470(self->rects[1], 1);
          FUN_00105470(self->rects[2], 1);
          FUN_00105470(self->rects[3], 1);
          FUN_00105470(self->rects[5], 1);
          self->sub->v1(1);
        } else if (sel == 2) {
          FUN_001bfc3c(&DAT_003eaad8, 3);
          self->done = 1;
          DAT_003eaaf6 = 1;
        }
        break;
      }
      self->sub->accepted = 0;
    } else if (!s->moved && (Flag() ^ 1)) {
      FUN_001bfc3c(&DAT_003eaad8, 4);
      FUN_000114c0(self->selected, 0, 0x2c);
      FUN_00111aa4(self->sub, 0, 0);
      for (i = 0; i < 3; i++) {
        Rect *r;
        float scale;
        FUN_001055d8(self->rects[i]);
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
        FUN_0027aa2c(self, 8);
        break;
      }
    }
  }
  self->counter++;
}
