/* The C++ library's vector with its append(count, value) member, for elements that have a constructor. C++ only; the names
   are descriptions, not the library's own. */
#ifndef HST_APPEND_VECTOR_H
#define HST_APPEND_VECTOR_H

inline void *operator new(unsigned, void *place) { return place; }

/* Empty argument of the library's overloads for a count and a value. */
struct CountTag {};

/* A source that uses append() declares, for its element type, the two functions of the game that append() calls:
   GrowVector(vector, missing) and AppendSlow(vector, count, value). */
template <class T> struct AppendVector {
  T *data;           /* 0x00 */
  unsigned size;     /* 0x04 */
  unsigned capacity; /* 0x08 */

  /* Adds count copies of value: in place when they fit, otherwise with a new block. */
  void append(unsigned count, const T &value)
  {
    if (count > capacity || capacity - count < size) {
      GrowVector(this, size + count - capacity);
    } else {
      T *place = data + size;
      for (; count != 0; --count) {
        new (place) T(value);
        ++place;
        ++size;
      }
      return;
    }
    AppendSlow(this, count, value);
  }
};

#endif
