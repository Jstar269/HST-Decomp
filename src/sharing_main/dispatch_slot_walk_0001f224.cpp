/* HSTMATCH module=hstp_trans_main.prx start=0x0001f224 end=0x0001f488 symbol=FUN_0001f224 lang=c++ */
/* Reconstruction by an AI agent: port of dispatch_slot_walk_0001f3ec.cpp from the other module, addresses and asserts taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): wrote the walk with list iterators and the notifies as plain virtual calls in place of helpers with an empty argument; made the head of the list a member; exact match verified; names and types await human review. */
struct Obj;

struct Link {
  Link *prev;
  Link *next;
};
struct Node : Link {
  Obj *obj;
};

struct LinkIt {
  Link *node;
  LinkIt() {}
  LinkIt(Link *n) : node(n) {}
  Node *operator->() const { return static_cast<Node *>(node); }
};
inline bool operator!=(const LinkIt &a, const LinkIt &b) { return a.node != b.node; }
inline bool operator==(const LinkIt &a, const LinkIt &b) { return a.node == b.node; }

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
  Link links;
  LinkIt cursor;
  unsigned char pad18[8];
  unsigned char gate[4];
  Slot slot[3];
};

extern "C" {
extern const char DAT_0037521c[], DAT_00375268[], DAT_0037525c[], DAT_00375344[], DAT_0037536c[];
void FUN_0001ecfc(const char *, ...);
void FUN_0001f224(Obj *self, int idx, int off);
}

extern "C" void FUN_0001f224(Obj *self, int idx, int off)
{
  LinkIt *cp;
  LinkIt head;
  LinkIt cur;
  LinkIt c;

  if (!(self->f4 == 0x01234567)) {
    FUN_0001ecfc(DAT_0037521c, DAT_00375268, DAT_0037525c, 379);
    for (;;) {}
  }
  if (!(self->cursor == LinkIt(&self->links))) {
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
        self->notify0();
        break;
      case 1:
        self->notify1();
        break;
      case 2:
        self->notify2();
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
  cur = LinkIt(self->links.next);
  cp = &self->cursor;
  head = LinkIt(&self->links);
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
    if (c == LinkIt(&self->links))
      break;
    if (c == cur)
      *cp = LinkIt(c.node->next);
    cur = *cp;
  }
  *cp = LinkIt(&self->links);
}
