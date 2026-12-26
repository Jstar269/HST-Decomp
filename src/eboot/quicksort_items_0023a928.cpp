/* HSTMATCH module=EBOOT.BIN start=0x0023a928 end=0x0023b020 symbol=FUN_0023a928 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (structure from src/eboot/quicksort_entries_000451c8.cpp, comparator from order_three_keys_0023b1e8.cpp); matching idiom: the first iterator comes in as a plain pointer (register order); exact match verified; names and types await human review. */
struct Key {
    unsigned short s[6];
    unsigned int w;
};

struct Entry {
    unsigned char type;
    char pad[3];
    Key key;
};

extern "C" {
extern Entry *FUN_0016bc30(int);
extern unsigned char FUN_00238cc0(Key *, Key *);
}

/* Comparator functor (empty class, passed by value). */
struct KeyLess {
    int operator()(const int &x, const int &y) const {
        Entry *eX = FUN_0016bc30(x);
        Entry *eY = FUN_0016bc30(y);
        int isX = (eX->type - 4U) < 2;
        int isY = (eY->type - 4U) < 2;
        if (isX != 0 && isY != 0) {
            return FUN_00238cc0(&eX->key, &eY->key);
        }
        if (isX && !isY) return 1;
        if (!isX && isY) return 1;
        return 0;
    }
};

/* One-pointer iterator passed by value. */
struct Iter {
    int *p;
    Iter(int *q) : p(q) {}
    int &operator*() const { return *p; }
    Iter &operator++() { ++p; return *this; }
    Iter &operator--() { --p; return *this; }
    Iter operator+(int n) const { return Iter(p + n); }
    Iter operator-(int n) const { return Iter(p - n); }
    int operator-(const Iter &o) const { return p - o.p; }
    bool operator==(const Iter &o) const { return p == o.p; }
    bool operator!=(const Iter &o) const { return !(*this == o); }
    bool operator>=(const Iter &o) const { return !(*this < o); }
    bool operator<(const Iter &o) const { return p < o.p; }
};

static inline void IterSwap(Iter a, Iter b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

#define LT(a, b) comp(*(a), *(b))

extern "C" {
extern int DAT_002f5400;
void FUN_0023b1e8(Iter a, Iter b, Iter c, KeyLess comp);
void FUN_0023b43c(Iter first, Iter last, KeyLess comp);
}

inline void Bump()
{
  DAT_002f5400 = DAT_002f5400 + 1;
  if (DAT_002f5400 >= 5)
    DAT_002f5400 = -4;
}

/* Sorts indices of items by the key of the item (randomised-pivot quicksort of the C++ library). */
extern "C" void FUN_0023a928(int *firstp, Iter last, KeyLess comp)
{
  Iter first(firstp);
  for (;;) {
    int n = last - first;
    if (n <= 1)
      return;
    if (n < 21) {
      FUN_0023b43c(first, last, comp);
      return;
    }
    int q1 = n / 4;
    Iter m1 = first + (q1 + DAT_002f5400 % 5);
    Bump();
    int q2 = (n * 3) / 4;
    Iter m2 = first + (q2 + DAT_002f5400 % 5);
    Bump();
    Iter j = last - 1;
    Iter lm = j;
    FUN_0023b1e8(m1, m2, j, comp);
    Iter i = first;
    while (LT(i, lm))
      ++i;
    do {
      --j;
    } while (i != j && !LT(j, lm));
    if (i < j) {
      IterSwap(i, j);
      ++i;
      for (;;) {
        while (LT(i, lm))
          ++i;
        do {
          --j;
        } while (!LT(j, lm));
        if (i >= j)
          break;
        IterSwap(i, j);
        ++i;
      }
    }
    if (i == first) {
      IterSwap(i, lm);
      ++i;
      Iter j2 = last - 1;
      if (!LT(first, j2)) {
        while (i != last && !LT(first, i))
          ++i;
        if (i < j2)
          IterSwap(i, j2);
      }
      if (i < j2) {
        for (;;) {
          while (!LT(first, i))
            ++i;
          do {
            --j2;
          } while (LT(first, j2));
          if (i >= j2)
            break;
          IterSwap(i, j2);
          ++i;
        }
      }
      first = i;
    } else {
      if (i - first < last - i) {
        FUN_0023a928(first.p, i, comp);
        first = i;
      } else {
        FUN_0023a928(i.p, last, comp);
        last = i;
      }
    }
  }
}
