/* HSTMATCH module=EBOOT.BIN start=0x0005ed18 end=0x0005ee5c symbol=FUN_0005ed18 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the MotionModel of hst/model.h, and the two range tests are plain; exact match verified; names and types await human review. */

/* Sets an element of a growable int array (the data pointer `values`, the count `count`, the capacity
   `capacity`) and clears the element's bit in the parallel bitmap (`bits`, one bit per element). */
#include "hst/model.h"

typedef MotionModel Obj;

struct Tag {
};

extern "C" void FUN_0005ee5c(Obj *, unsigned);
extern "C" void FUN_0005f58c(int **, unsigned);
extern "C" void FUN_0005f230(unsigned **, unsigned);
extern "C" void FUN_0005f4d8(int **, unsigned, int *, Tag);
extern "C" void FUN_0005f32c(unsigned **, unsigned, int);

/* The number of elements that there is memory for. */
inline unsigned Cap(const Obj *o) { return o->capacity; }

extern "C" void FUN_0005ed18(Obj *self, unsigned index, unsigned value)
{
  FUN_0005ee5c(self, index);
  if (self->capacity <= index) {
    unsigned n = (index + 16) & 0xfffffff0u;
    if (Cap(self) < n) {
      FUN_0005f58c(&self->values, n);
    }
    if ((self->bitWords << 5) < n) {
      FUN_0005f230(&self->bits, n);
    }
  }
  if (self->count <= index) {
    int zero = 0;
    unsigned count = index + 1;
    if (self->count < count) {
      FUN_0005f4d8(&self->values, count - self->count, &zero, Tag());
    } else if (count < self->count) {
      unsigned delta = self->count - count;
      self->count = self->count - delta;
    }
    FUN_0005f32c(&self->bits, count, 0);
  }
  self->values[index] = value;
  self->bits[index >> 5] &= ~(1u << (index & 0x1f));
}
