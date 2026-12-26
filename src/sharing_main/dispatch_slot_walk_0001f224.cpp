/* HSTMATCH module=hstp_trans_main.prx start=0x0001f224 end=0x0001f488 symbol=FUN_0001f224 lang=c++ */
/* Reconstruction by an AI agent: port of dispatch_slot_walk_0001f3ec.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/dispatch_slot_walk_0001f3ec.cpp. */
struct Tag {};

struct Obj;

struct Link {
  Link *prev;
  Link *next;
  Obj *obj;
};

struct Slot {
  unsigned char active;
  unsigned char pending;
  unsigned short pad;
  int off;
};

struct Obj {
  virtual void v0();
  virtual void notify0();
  virtual void notify1();
  virtual void notify2();
  int f4;
  int count;
  Link *prev;
  Link *first;
  Link *cursor;
  unsigned char pad18[8];
  unsigned char gate[4];
  Slot slot[3];
};

extern "C" {
extern const char DAT_0037521c[], DAT_00375268[], DAT_0037525c[], DAT_00375344[], DAT_0037536c[];
void FUN_0001ecfc(const char *, ...);
void FUN_0001f224(Obj *self, int idx, int off);
}

static inline void Notify0(Obj *s, Tag t) { s->notify0(); }
static inline void Notify1(Obj *s, Tag t) { s->notify1(); }
static inline void Notify2(Obj *s, Tag t) { s->notify2(); }

extern "C" void FUN_0001f224(Obj *self, int idx, int off)
{
  Link **cp;
  Link *head;
  Link *cur;
  Link *c;

  if (!(self->f4 == 0x01234567)) {
    FUN_0001ecfc(DAT_0037521c, DAT_00375268, DAT_0037525c, 379);
    for (;;) {}
  }
  if (!(self->cursor == (Link *)&self->prev)) {
    FUN_0001ecfc(DAT_0037521c, DAT_00375344, DAT_0037525c, 380);
    for (;;) {}
  }
  if (self->gate[off] == 0)
    return;
  if (self->slot[idx].pending == 0)
    return;
  if (self->slot[idx].active != 0) {
    if (self->slot[idx].off == off) {
      switch (idx) {
      case 0:
        Notify0(self, Tag());
        break;
      case 1:
        Notify1(self, Tag());
        break;
      case 2:
        Notify2(self, Tag());
        break;
      default:
        FUN_0001ecfc(DAT_0037521c, DAT_0037536c, DAT_0037525c, 406);
        for (;;) {}
      }
      if (!(self->f4 == 0x01234567)) {
        FUN_0001ecfc(DAT_0037521c, DAT_00375268, DAT_0037525c, 409);
        for (;;) {}
      }
    }
  }
  if (self->count == 0)
    return;
  cur = self->first;
  cp = &self->cursor;
  head = (Link *)&self->prev;
  self->cursor = cur;
  while (cur != head) {
    FUN_0001f224(cur->obj, idx, off);
    if (!(self->f4 == 0x01234567)) {
      FUN_0001ecfc(DAT_0037521c, DAT_00375268, DAT_0037525c, 426);
      for (;;) {}
    }
    if (self->count == 0)
      break;
    c = *cp;
    if (c == (Link *)&self->prev)
      break;
    if (c == cur)
      *cp = c->next;
    cur = *cp;
  }
  *cp = (Link *)&self->prev;
}
