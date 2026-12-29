/* HSTMATCH module=hstp_trans_main.prx start=0x0018d5d0 end=0x0018d978 symbol=FUN_0018d5d0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the rectangles are those of the numbered icons, items[93 + i], in place of three moving offsets; the picture is drawn by an inline function that moves it by an offset, 0.0f here; exact match verified; names and types await human review. */
enum { ITEM_SKILL_PICTURE = 93, PICTURES = 4 };

struct Rect {
  char pad0[4];
  short x1, y1, x2, y2;
};
struct Vobj {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
};
struct Scale {
  char pad[0x60];
  float f60;
};
/* One of the numbered icons; its picture starts with a rectangle. */
struct IconItem {
  Rect *rect;
  int baseFrame;
  char pad08[0x14 - 8];
};

struct Obj {
  char pad0[4];
  Vobj *p4;
  void *p8;
  unsigned char on;
  unsigned char on2;
  Vobj *p10;
  char pad1[0x24 - 0x14];
  Scale *p24;
  char pad2[0x44 - 0x28];
  IconItem items[215];
  char pad3[0x1228 - 0x1110];
  void *tgt[4];
  char pad4[0x1f45 - 0x1238];
  unsigned char flag1f45;
  char pad5[2];
  Vobj *p1f48;
  char pad6[0x2864 - 0x1f4c];
  Vobj *p2864;
};
struct Ctx178 {
  char pad[0x50];
  int f50;
  char pad1[0x59 - 0x54];
  unsigned char f59;
};
struct Game {
  char pad[0x178];
  Ctx178 *c178;
};

extern int DAT_00387fa4;
extern int DAT_00387fa8;
extern int DAT_003ea858;
extern "C" {
void FUN_00051e30(void *tex, int a, int b, int w, int h, int c, int d);
void FUN_00052354(void *tex, unsigned color, float u0, float v0, float x0, float y0, float u1, float v1,
                  float x1, float y1, float z);
void FUN_000522c0(void *tex);
void FUN_0005ffd8(void *, int);
int FUN_00179388(int);
Game *FUN_00177e98();
int FUN_00185df4(int);
}

inline const int &Min(const int &a, const int &b) { return b < a ? b : a; }

/* Draws a part of a texture to a rectangle of the screen that is moved by dx at its left edge. */
inline void DrawPart(void *tex, float u0, float v0, float x0, float y0, float u1, float v1, float x1, float y1, float dx)
{
  FUN_00052354(tex, 0x80808080, u0, v0, x0 + dx, y0, u1, v1, x1, y1, 16.0f);
}

extern "C" void FUN_0018d5d0(Obj *self, int mode)
{
  if (self->on) {
    self->p10->v3();
    if (self->on2) {
      int w = (short)(self->items[ITEM_SKILL_PICTURE].rect->x2 - self->items[ITEM_SKILL_PICTURE].rect->x1);
      int h = (short)(self->items[ITEM_SKILL_PICTURE].rect->y2 - self->items[ITEM_SKILL_PICTURE].rect->y1) + 1;
      float mx = (float)((64 - w) / 2);
      float my = (float)((64 - h) / 2);
      if (mx < 0.0f) mx = 0.0f;
      if (my < 0.0f) my = 0.0f;
      float tr = (float)(h - 64);
      if (tr < 0.0f) tr = 0.0f;
      float ww = (float)Min(w, DAT_00387fa4);
      float hh = (float)Min(h, DAT_00387fa8);
      int off = (int)self->p24->f60;
      if (mode != 0x7fff && mode != 0x7ffe) {
        int n = FUN_00179388(mode);
        for (int i = 0; i < PICTURES; i++) {
          if (i < n) {
            void *t = self->tgt[i];
            IconItem *item = &self->items[ITEM_SKILL_PICTURE + i];
            int x1 = item->rect->x1 + off;
            int y1 = item->rect->y1 - 1;
            int x2 = item->rect->x2 + off;
            int y2 = item->rect->y2;
            FUN_00051e30(t, 0, 0, 480, 272, 0, 0);
            DrawPart(t, mx, my + 1.0f, (float)x1, (float)y1 + tr + 1.0f, mx + ww, my + hh, (float)x2, (float)y2, 0.0f);
            FUN_000522c0(t);
          }
        }
      }
    }
  }
  if (self->flag1f45) {
    self->p1f48->v3();
    self->p2864->v3();
  }
  if (self->p4) self->p4->v3();
  if (FUN_00177e98()->c178->f59 != 0 && FUN_00177e98()->c178->f50 < 2 && self->p8 != 0)
    FUN_0005ffd8(self->p8, FUN_00185df4(DAT_003ea858));
}
