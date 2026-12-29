/* The C++ library's string of 12 bytes, which holds a short text in itself and a longer one on the heap. C++ only; the
   names are descriptions, not the library's own. */
#ifndef HST_SHORT_STRING_H
#define HST_SHORT_STRING_H

/* Iterator tags as the C++ library derives them; a range of characters is passed with the forward one. */
struct InputTag {};
struct ForwardTag : InputTag {};

/* A text on the heap; bit 0 of the first word is set. */
struct HeapText {
  unsigned capacity; /* 0x00 with the heap flag in bit 0 */
  unsigned length;   /* 0x04 */
  char *text;        /* 0x08 */
};

union ShortString {
  HeapText heap;
  char inside[sizeof(HeapText)]; /* the flag byte, then the short text */
  bool OnHeap() const { return heap.capacity & 1; }
};

extern "C" {
void FUN_00003ed4(ShortString *self, unsigned length); /* reserve */
/* replace count characters at position by the range [first, last) */
void FUN_00003370(ShortString *self, unsigned position, unsigned count, const char *first, const char *last, ForwardTag);
}

/* Copy constructor of the string. */
inline void CopyString(ShortString *self, const ShortString *other)
{
  if (!other->OnHeap()) {
    *self = *other;
  } else {
    self->heap.capacity = 0;
    self->heap.length = 0;
    self->heap.text = 0;
    FUN_00003ed4(self, other->heap.length);
    FUN_00003370(self, 0, 0, other->heap.text, other->heap.text + other->heap.length, ForwardTag());
  }
}

#endif
