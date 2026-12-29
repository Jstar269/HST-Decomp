/* The C++ library's vector of plain elements (numbers, pointers) as its copy constructors and range initialisations use
   it: the elements are copied with memmove. C++ only; the names are descriptions, not the library's own. */
#ifndef HST_PLAIN_VECTOR_H
#define HST_PLAIN_VECTOR_H

/* Empty argument that chooses the overload of a vector's reserve function. */
struct ReserveTag {};

template <class T> struct PlainVector {
  T *data;           /* 0x00 */
  int size;          /* 0x04 */
  unsigned capacity; /* 0x08 */
  T *end() { return data + size; }
  /* Counts the elements [first, last), which were copied behind the old end. */
  void AddSize(const T *first, const T *last) { size += last - first; }
};

extern "C" void *FUN_000111c0(void *to, const void *from, unsigned bytes); /* memmove */

/* The library's distance() and copy() for pointers to plain elements. The difference of two pointers is an int here; the
   game computes it a second time for the size, which only a distance of another type (long) gives. */
template <class T> inline long PointerDistance(const T *first, const T *last) { return last - first; }
template <class T> inline void CopyElements(T *first, T *last, T *to)
{
  FUN_000111c0(to, first, (last - first) * sizeof(T));
}

#endif
