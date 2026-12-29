/* HSTMATCH module=hstp_trans_main.prx start=0x00264b2c end=0x00264d04 symbol=FUN_00264b2c lang=c++ */
/* Clone of src/eboot/slot_deque_membership_002546b4.cpp (hstclone.py tag s10170158a1r2s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the shared slot queue and scan its deque for pending entries; exact match verified; names and types await human review. */
#include "hst/slot_queue.h"

typedef int Elem;
typedef Elem *Block;

struct MapIt {
  Block *ptr;
  Block *beg;
  Block *first;
  Block *end;
  MapIt() {}
  MapIt(const MapIt &o) : ptr(o.ptr), beg(o.beg), first(o.first), end(o.end) {}
};

struct Iter {
  MapIt i_;
  Elem *cur_;
  Elem *end_;
  Iter() {}
  Iter(const Iter &o) : i_(o.i_), cur_(o.cur_), end_(o.end_) {}
  Elem &operator*() const { return *cur_; }
  Iter &operator++()
  {
    ++cur_;
    if (cur_ == end_) {
      ++i_.ptr;
      if (i_.ptr == i_.end) i_.ptr = i_.beg;
      Elem *b = *i_.ptr;
      end_ = b + 128;
      cur_ = b;
    }
    return *this;
  }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.cur_ == b.cur_; }
inline bool operator!=(const Iter &a, const Iter &b) { return a.cur_ != b.cur_; }

extern "C" Iter FUN_0026acbc(SlotDeque *d, unsigned pos);

/* Iterators at the start and past the end of the queue. */
inline Iter DequeBegin(SlotDeque *q) { return FUN_0026acbc(q, 0); }
inline Iter DequeEnd(SlotDeque *q) { return FUN_0026acbc(q, q->length); }

/* Entry started for a slot; virtual slot 2 is called with the slot's value. */
struct Ent {
  virtual void v0();
  virtual void v1();
  virtual void m(int);
};

extern "C" Ent *DAT_003f468c[];
extern "C" void *DAT_003e1a08;
extern "C" int FUN_00264d0c(SlotQueueObj *, int);
extern "C" void *FUN_0008f108(void *, int);
extern "C" void FUN_00059e58(void *);
extern "C" void FUN_0005fec8(void *);
extern "C" void FUN_0005ffd8(void *, int);

/* Per-frame update: for each slot, checks whether it is pending or queued. A slot that is neither and passes
   the check calls its entry's virtual method; a queued or pending slot whose flag byte at 0xf0 is clear gets its pane helpers called. */
extern "C" void FUN_00264b2c(SlotQueueObj *self)
{
  for (int i = 0; i < self->count; i++) {
    bool found = false;
    if (self->state[i] == SLOT_STATE_PENDING) {
      found = true;
    } else {
      Iter it;
      for (it = DequeBegin(&self->queue); it != DequeEnd(&self->queue); ++it) {
        if (*it == i) {
          found = true;
          break;
        }
      }
    }
    if (!found && FUN_00264d0c(self, i) != 0 && DAT_003f468c[i] != 0) {
      DAT_003f468c[i]->m(self->unk60[i]);
    }
    if (found && self->unkf0[i] == 0) {
      void *h = FUN_0008f108(DAT_003e1a08, i);
      FUN_00059e58(h);
      FUN_0005fec8(h);
      FUN_0005ffd8(FUN_0008f108(DAT_003e1a08, i), self->unk60[i]);
    }
  }
}
