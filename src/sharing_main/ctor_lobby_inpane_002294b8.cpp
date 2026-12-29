/* HSTMATCH module=hstp_trans_main.prx start=0x002294b8 end=0x00229888 symbol=FUN_002294b8 lang=c++ data=0x003982ec */
/* Reconstruction by an AI agent: port of ctor_lobby_inpane_00219fa0.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the panes and elements are PaneList members, the loops index them, and the two tables of menu lines are initialised arrays; exact match verified; MATCH-PENDING matching idiom: the element just stored is read back through the inline Element() with a const pointer, which computes its address again; indexed like the other elements it is 5 words off; names and types await human review. Data: the initialisers of the two tables of menu lines and the name of the layout (0x003982ec-0x00398354) are defined in place and placed with data=. */
/* Constructor of the lobby's menu pane (siblings: ctor_parts_lobby_0022c5a0.cpp and the other panes of hst/inp_panes.h). */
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
extern char DAT_003b28b4[];
extern float DAT_00397f08;
extern char *DAT_00397f3c[];
extern ElemSpec DAT_00398178[];
extern int DAT_0039827c;
extern int DAT_00397f0c[];
void FUN_0010873c(void *);
void FUN_00109a44(void *, char *, int);
void FUN_00108e6c(float, void *);
Widget *FUN_00109304(void *, char *, int);
Elem *FUN_00108124(void *, char *);
void FUN_00105570(void *, int);
void FUN_00105470(void *, int);
int FUN_001d5580();
void FUN_00108558(void *);
void FUN_00111aa4(void *, int, int);
void FUN_000224c0(float, void *, void *);
void *FUN_00000bcc(int);
void *FUN_001196d8(void *);
int FUN_0020d1e0(int, int, int);
void FUN_0011988c(void *, int, int);
void FUN_001090f4(void *, int);

/* An element of the menu, read through a const pointer (see the note). */
static inline Elem *Element(const LobbyInPane *pane, long i)
{
  return pane->elems.item[i];
}

/* Loads the layout of the lobby's menu, finds its elements and chooses the lines of the menu. */
LobbyInPane *FUN_002294b8(LobbyInPane *self)
{
  FUN_0010873c(self);
  self->vtable = DAT_003b28b4;
  self->unke0 = 0;
  FUN_00109a44(self, "data/menu/lobby/lobbyinpane/commandlayouter.lay", 1);
  FUN_00108e6c(DAT_00397f08, self);
  for (int i = 0; i < PANE_COUNT; i++) {
    (self->panes[i] = FUN_00109304(self, DAT_00397f3c[i], 0))->SetState(-3);
  }
  for (int i = 0; i < ELEM_COUNT; i++) {
    ElemSpec *e = &DAT_00398178[i];
    int pane = e->pane;
    Elem *h = FUN_00108124(self->panes[pane], e->name);
    self->elems[i] = h;
    FUN_00105570(h, -256);
    e->result = Element(self, i)->unk24;
  }
  for (int i = 7; i <= 13; i++)
    FUN_00105470(self->elems[i], 1);
  self->selected = 0;
  int own[OPTION_COUNT] = { 1, 3, 4, 5, 6, 7, 7 };
  int other[OPTION_COUNT] = { 1, 0, 3, 4, 5, 6, 7 };
  for (int i = 0; i < OPTION_COUNT; i++)
    self->options[i] = FUN_001d5580() != 0 ? other[i] : own[i];
  self->unk108 = FUN_001d5580() != 0 ? 6 : 5;
  {
    int cell = DAT_0039827c + !(FUN_001d5580() != 0);
    Elem *m = self->elems[21];
    m->unk24 = cell;
    m->unk28 = cell;
  }
  self->panes[0]->x = 8.0f;
  FUN_00108558(self->panes[0]);
  self->panes[2]->x = 8.0f;
  FUN_00108558(self->panes[2]);
  {
    Widget *w = self->elems[22]->widget;
    self->cursor = w;
    w->unkd8 = 0;
    w->unk114 = 1;
    FUN_00111aa4(self->cursor, self->selected, 2);
    FUN_000224c0(0.8f, self->cursor->vecA, self->cursor->vecA);
    FUN_000224c0(0.8f, self->cursor->vecB, self->cursor->vecB);
    self->cursor->x = 32.0f;
    self->cursor->y = 33.0f;
    self->cursor->SetState(-2);
    FUN_00108558(self->cursor);
  }
  {
    void *p = FUN_00000bcc(0x7c);
    if (p != 0) {
      p = FUN_001196d8(p);
    }
    self->unke0 = p;
    if (p != 0) {
      int r = FUN_0020d1e0(0x12, 0x21, DAT_00397f0c[self->options[self->selected]]);
      FUN_0011988c(self->unke0, r, 0);
      FUN_00108e6c(100000.0f, self->unke0);
      FUN_001090f4(self->unke0, -1);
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
