/* HSTMATCH module=EBOOT.BIN start=0x0001f3ec end=0x0001f540 symbol=FUN_0001f3ec lang=c++ */
/* Reconstruction by an AI agent from the disassembly (rebuilt as C++ with real virtual calls from the dsn2 near miss); corrected by an AI agent (Claude Code, claude-opus-5-6): wrote the walk with list iterators and the notifies as plain virtual calls in place of helpers with an empty argument; made the head of the list a member; exact match verified; names and types await human review. */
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

extern "C" void FUN_0001f3ec(Obj *self, int idx, int off)
{
  LinkIt *cp;
  LinkIt head;
  LinkIt cur;
  LinkIt c;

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
    FUN_0001f3ec(cur->obj, idx, off);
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
