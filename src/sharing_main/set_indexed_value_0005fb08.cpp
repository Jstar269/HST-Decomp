/* HSTMATCH module=hstp_trans_main.prx start=0x0005fb08 end=0x0005fc4c symbol=FUN_0005fb08 lang=c++ */
/* Clone of src/eboot/set_indexed_value_0005ed18.cpp (hstclone.py tag km1): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the text of the EBOOT half with the MotionModel of hst/model.h, and the two range tests are plain; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

/* Sets an element of a growable int array (the data pointer `values`, the count `count`, the capacity
   `capacity`) and clears the element's bit in the parallel bitmap (`bits`, one bit per element). */
#include "hst/model.h"

typedef MotionModel Obj;

struct Tag {
};

extern "C" void FUN_0005fc4c(Obj *, unsigned);
extern "C" void FUN_0006037c(int **, unsigned);
extern "C" void FUN_00060020(unsigned **, unsigned);
extern "C" void FUN_000602c8(int **, unsigned, int *, Tag);
extern "C" void FUN_0006011c(unsigned **, unsigned, int);

/* The number of elements that there is memory for. */
inline unsigned Cap(const Obj *o) { return o->capacity; }

extern "C" void FUN_0005fb08(Obj *self, unsigned index, unsigned value)
{
  FUN_0005fc4c(self, index);
  if (self->capacity <= index) {
    unsigned n = (index + 16) & 0xfffffff0u;
    if (Cap(self) < n) {
      FUN_0006037c(&self->values, n);
    }
    if ((self->bitWords << 5) < n) {
      FUN_00060020(&self->bits, n);
    }
  }
  if (self->count <= index) {
    int zero = 0;
    unsigned count = index + 1;
    if (self->count < count) {
      FUN_000602c8(&self->values, count - self->count, &zero, Tag());
    } else if (count < self->count) {
      unsigned delta = self->count - count;
      self->count = self->count - delta;
    }
    FUN_0006011c(&self->bits, count, 0);
  }
  self->values[index] = value;
  self->bits[index >> 5] &= ~(1u << (index & 0x1f));
}
