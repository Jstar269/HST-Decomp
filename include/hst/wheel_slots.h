/* Slots of the prize wheel: the widget rectangle, the wheel's state and the centring helpers. Field names are a guess
   from the sources that use them. */
#ifndef HST_WHEEL_SLOTS_H
#define HST_WHEEL_SLOTS_H

struct Vec4 {
  float x, y, z, w;
} __attribute__((aligned(16)));

struct Mat4 {
  Vec4 r0, r1, r2, r3;
};

struct Curve {
  Mat4 m;
  Mat4 *basis;
  Curve();
};

struct Rect {
  unsigned color;
  short x0;
  short y0;
  short x1;
  short y1;
  char pad0c[2];
  unsigned short flags;
  char pad10[0x24 - 0x10];
  int index0;
  int index1;
  void SetIndex(int n) { index0 = n; index1 = n; }
  void CopyBox(const Rect *o)
  {
    x0 = o->x0;
    y0 = o->y0;
    x1 = o->x1;
    y1 = o->y1;
  }
};

struct Size16 { short w, h; };

struct Sub {
  int x;
  Sub();
};

/* Blinking sprite. */
struct WheelCell {
  WheelCell();
  virtual void Step(Rect *target, int speed);
  int time;
  int phase;
};

/* Swinging arrow beside the wheel. */
struct WheelArrow {
  Rect *mark;
  short x0;
  int time;
  signed char flip;
  WheelArrow();
};

/* Where one of the six entries of the ring stands and how large it is there. */
struct WheelRingPos { short x, y; float scale; };

/* Where one of the four marks beside the wheel stands. */
struct WheelMarkPos { short x, y; char pad4[4]; };

struct WheelPanel {
  virtual void s0();
  virtual void Show(int on);
  virtual void SetIdle(int on);
};

struct WheelDialog {
  WheelDialog();
  virtual void s0();
  virtual void s1();
  virtual void Update();
  virtual void s3();
  virtual void s4();
  virtual void s5();
  virtual void Open();
  virtual void s7();
  virtual int IsOpen();
};

/* Base of the menu pages. */
struct B_00102e38 {
  B_00102e38();
  virtual void v0();
  char pad04[0x54 - 4];
};

/* Point of the closed curve on which the slots move: x, y and the size. */
struct WheelKey : Vec4 {
  WheelKey();
};

/* The figure beside the wheel that speaks the advice; its last part has a constructor of its own. */
struct WheelGuide {
  char pad00[0x200];
  WheelGuide();
};

struct WheelGuideTail {
  char pad00[0x80];
  WheelGuideTail();
};

/* The windows that open over the menu. */
struct WheelWindows {
  char pad00[0xbe0];
  WheelWindows();
};

struct Wheel : B_00102e38 {
  unsigned state;
  unsigned prevState;
  int ticks;
  int frame;
  void *backgrounds;
  WheelPanel *panel;
  Rect *rects[6];
  Rect *next;
  Rect *front;
  Rect *cursor;
  WheelCell cell;
  WheelRingPos ringPos[6];
  int first;
  int base;
  int cur;
  int nextCur;
  unsigned repeatLeft;
  unsigned repeatRight;
  WheelMarkPos markPos[4];
  Rect *mark[4];
  Rect *arrow[4];
  WheelArrow arrowCell[4];
  Sub markPhase[2];
  Rect *shade;
  char pad170[6];
  short shadeY;
  float unk178;
  Rect *w1;
  Sub sub;
  Rect *w2;
  char pad188[0x190 - 0x188];
  Curve curve;
  WheelKey keys[9];
  float offset;
  float goal;
  short centerX;
  short centerY;
  Size16 near;
  Size16 far;
  char pad284[0x290 - 0x284];
  WheelGuide guide;
  WheelGuideTail guideTail;
  float frames;
  Rect *title;
  int titleIndex;
  int count;
  int menu;
  unsigned char entering;
  char pad525[0x530 - 0x525];
  WheelWindows windows;
  WheelDialog dialog;
  char pad1114[0x1198 - 0x1114];
  Rect *caption;
  void *letter;
  Wheel();
  virtual void v0();
};

static inline short Width(const Rect *r) { return r->x1 - r->x0; }
static inline short Height(const Rect *r) { return r->y1 - r->y0; }
static inline short MidX(const Rect *r) { return (r->x0 + r->x1) / 2; }
static inline short MidY(const Rect *r) { return (r->y0 + r->y1) / 2; }

static inline void CenterX(Rect *r, short c)
{
  int w = Width(r);
  short nx = c - w / 2;
  short ox = r->x0;
  r->x0 = nx;
  r->x1 += nx - ox;
}

static inline void CenterY(Rect *r, short c)
{
  int h = Height(r);
  short ny = c - h / 2;
  short oy = r->y0;
  r->y0 = ny;
  r->y1 += ny - oy;
}

static inline void CenterAt(Rect *r, short cx, short cy)
{
  CenterX(r, cx);
  CenterY(r, cy);
}

#endif
