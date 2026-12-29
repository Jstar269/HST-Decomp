/* HSTMATCH module=EBOOT.BIN start=0x00219fa0 end=0x0021a370 symbol=FUN_00219fa0 lang=c++ data=0x002eff20 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the panes and elements are PaneList members, the loops index them, and the two tables of menu lines are initialised arrays; exact match verified; MATCH-PENDING matching idiom: the element just stored is read back through the inline Element() with a const pointer, which computes its address again; indexed like the other elements it is 5 words off; names and types await human review. Data: the initialisers of the two tables of menu lines and the name of the layout (0x002eff20-0x002eff88) are defined in place and placed with data=. */
/* Constructor of the lobby's menu pane (siblings: ctor_parts_lobby_0021d02c.cpp and the other panes of hst/inp_panes.h). */
#include "hst/inp_panes.h"

/* Layout element object (a polymorphic widget; only the used fields are named). */
struct Widget {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void SetState(int);
  char pad04[0x30 - 4];
  float vecA[4];            /* 0x30 */
  float vecB[4];            /* 0x40 */
  char pad50[0x10];
  float x;                  /* 0x60 */
  float y;                  /* 0x64 */
  char pad68[0xd8 - 0x68];
  int unkd8;                /* 0xd8 */
  char padDC[0x114 - 0xdc];
  char unk114;              /* 0x114 */
};
/* Named layout element: lookup handle into the layout file. */
struct Elem {
  char pad00[0x20];
  Widget *widget;           /* 0x20 */
  int unk24;                /* 0x24 */
  int unk28;                /* 0x28 */
};
/* One row of the element table: which pane to search, the element name, and the value read back. */
struct ElemSpec {
  int pane;
  char *name;
  int result;
};
enum {
  ELEM_COUNT = 31,
  PANE_COUNT = 3,
  OPTION_COUNT = 7
};
struct LobbyInPane {
  char *vtable;             /* 0x00 */
  char pad04[0x50];
  char unk54;               /* 0x54 */
  PaneList<Widget *, PANE_COUNT> panes; /* 0x58 */
  PaneList<Elem *, ELEM_COUNT> elems; /* 0x64 */
  void *unke0;              /* 0xe0 */
  Widget *cursor;           /* 0xe4 */
  int selected;             /* 0xe8 index into options */
  PaneList<int, OPTION_COUNT> options; /* 0xec */
  int unk108;               /* 0x108 */
  int unk10c;               /* 0x10c */
  int unk110;               /* 0x110 */
};

extern "C" {
extern char DAT_003095e8[];
extern float DAT_002efb3c;
extern char *DAT_002efb70[];
extern ElemSpec DAT_002efdac[];
extern int DAT_002efeb0;
extern int DAT_002efb40[];
void FUN_00102e38(void *);
void FUN_00104118(void *, char *, int);
void FUN_00103540(float, void *);
Widget *FUN_001039d8(void *, char *, int);
Elem *FUN_001026b8(void *, char *);
void FUN_000ffc3c(void *, int);
void FUN_000ffb3c(void *, int);
int FUN_001c7158();
void FUN_00102c54(void *);
void FUN_0010b8cc(void *, int, int);
void FUN_00022498(float, void *, void *);
void *FUN_00000bcc(int);
void *FUN_001108fc(void *);
int FUN_001fea10(int, int, int);
void FUN_00110a78(void *, int, int);
void FUN_001037c8(void *, int);

/* An element of the menu, read through a const pointer (see the note). */
static inline Elem *Element(const LobbyInPane *pane, long i)
{
  return pane->elems.item[i];
}

/* Loads the layout of the lobby's menu, finds its elements and chooses the lines of the menu. */
LobbyInPane *FUN_00219fa0(LobbyInPane *self)
{
  FUN_00102e38(self);
  self->vtable = DAT_003095e8;
  self->unke0 = 0;
  FUN_00104118(self, "data/menu/lobby/lobbyinpane/commandlayouter.lay", 1);
  FUN_00103540(DAT_002efb3c, self);
  for (int i = 0; i < PANE_COUNT; i++) {
    (self->panes[i] = FUN_001039d8(self, DAT_002efb70[i], 0))->SetState(-3);
  }
  for (int i = 0; i < ELEM_COUNT; i++) {
    ElemSpec *e = &DAT_002efdac[i];
    int pane = e->pane;
    Elem *h = FUN_001026b8(self->panes[pane], e->name);
    self->elems[i] = h;
    FUN_000ffc3c(h, -256);
    e->result = Element(self, i)->unk24;
  }
  for (int i = 7; i <= 13; i++)
    FUN_000ffb3c(self->elems[i], 1);
  self->selected = 0;
  int own[OPTION_COUNT] = { 1, 3, 4, 5, 6, 7, 7 };
  int other[OPTION_COUNT] = { 1, 0, 3, 4, 5, 6, 7 };
  for (int i = 0; i < OPTION_COUNT; i++)
    self->options[i] = FUN_001c7158() != 0 ? other[i] : own[i];
  self->unk108 = FUN_001c7158() != 0 ? 6 : 5;
  {
    int cell = DAT_002efeb0 + !(FUN_001c7158() != 0);
    Elem *m = self->elems[21];
    m->unk24 = cell;
    m->unk28 = cell;
  }
  self->panes[0]->x = 8.0f;
  FUN_00102c54(self->panes[0]);
  self->panes[2]->x = 8.0f;
  FUN_00102c54(self->panes[2]);
  {
    Widget *w = self->elems[22]->widget;
    self->cursor = w;
    w->unkd8 = 0;
    w->unk114 = 1;
    FUN_0010b8cc(self->cursor, self->selected, 2);
    FUN_00022498(0.8f, self->cursor->vecA, self->cursor->vecA);
    FUN_00022498(0.8f, self->cursor->vecB, self->cursor->vecB);
    self->cursor->x = 32.0f;
    self->cursor->y = 33.0f;
    self->cursor->SetState(-2);
    FUN_00102c54(self->cursor);
  }
  {
    void *p = FUN_00000bcc(0x7c);
    if (p != 0) {
      p = FUN_001108fc(p);
    }
    self->unke0 = p;
    if (p != 0) {
      int r = FUN_001fea10(0x12, 0x21, DAT_002efb40[self->options[self->selected]]);
      FUN_00110a78(self->unke0, r, 0);
      FUN_00103540(100000.0f, self->unke0);
      FUN_001037c8(self->unke0, -1);
      self->unk10c = 0;
    } else {
      self->unk10c = 0;
    }
  }
  self->unk110 = 0;
  self->unk54 = 0;
  return self;
}
}
