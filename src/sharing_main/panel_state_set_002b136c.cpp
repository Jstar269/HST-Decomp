/* HSTMATCH module=hstp_trans_main.prx start=0x002b136c end=0x002b16c0 symbol=FUN_002b136c lang=c++ */
/* Clone of src/eboot/panel_state_set_002a1f60.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the rectangle's bounds are read by name, its middle by a small helper; exact match verified; names and types await human review. */
#include "hst/letter_ui.h"

struct Vec4 {
  float x, y, z, w;
} __attribute__((aligned(16)));
struct Glob {
  char pad0[0xc];
  int unk0c;
  char pad1[0x52 - 0x10];
  unsigned char unk52;
};

extern "C" {
extern Glob *DAT_003daec4;
void FUN_00105470(void *, int);
void FUN_00108558(void *);
void FUN_0006433c(Glob *, float);
void FUN_000646f4(Glob *, Vec4 *, Vec4 *, int, int, int, float, float);
}

/* Middle of a rectangle. */
static inline short CenterX(const LetterRect *r) { return (r->left + r->right) / 2; }
static inline short CenterY(const LetterRect *r) { return (r->top + r->bottom) / 2; }

/* Switches the panel to a new state and shows/hides its parts for it. */
extern "C" void FUN_002b136c(LetterUi *self, int new_state)
{
  self->prev = self->state;
  self->state = new_state;
  self->unk08 = 0;
  int st = self->state;
  switch (st) {
  case LETTER_STATE_0:
    self->model->m1(1);
    {
      Glob *g = DAT_003daec4;
      g->unk0c = 0;
      g->unk52 = 0;
    }
    break;
  case LETTER_STATE_1:
    if (self->prev != 1) {
      if (self->prev == 0) {
        self->model->x = 120.0f;
        FUN_00108558(self->model);
      }
      self->model->m1(0);
      self->key10->m1(0);
      self->key20->m1(1);
      self->key30->m1(1);
      FUN_00105470(self->assign10, 0);
      FUN_00105470(self->assign20, 1);
      FUN_00105470(self->assign30, 1);
      FUN_00105470(self->letter, 1);
      Glob *g = DAT_003daec4;
      g->unk0c = 0;
      g->unk52 = 0;
    }
    break;
  case LETTER_STATE_2: {
    self->blend = 0;
    self->unk34 = CenterX(self->envelope);
    self->unk36 = CenterY(self->envelope);
    LetterRect *r = self->letter;
    float t = self->blend;
    short mx = CenterX(r);
    r->left = (short)(mx + t * (r->left - mx));
    r->right = (short)(mx + t * (r->right - mx));
    short my = CenterY(r);
    r->top = (short)(my + t * (r->top - my));
    r->bottom = (short)(my + t * (r->bottom - my));
    self->model->m1(0);
    self->key10->m1(1);
    self->key20->m1(1);
    self->key30->m1(1);
    FUN_00105470(self->assign10, 1);
    FUN_00105470(self->assign20, 1);
    FUN_00105470(self->assign30, 1);
    FUN_0006433c(DAT_003daec4, 1.0f + self->model->unk20);
    Vec4 b;
    Vec4 a;
    a.w = 0.75f;
    a.x = 0;
    a.y = 0;
    a.z = 0;
    b.x = 0;
    b.y = 0;
    b.z = 0;
    b.w = 0;
    FUN_000646f4(DAT_003daec4, &b, &a, 5, 0, 0, 65534.0f, -1.0f);
    break;
  }
  }
}
