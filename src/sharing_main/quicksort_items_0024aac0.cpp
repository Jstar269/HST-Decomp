/* HSTMATCH module=hstp_trans_main.prx start=0x0024aac0 end=0x0024b1b8 symbol=FUN_0024aac0 lang=c++ */
/* Reconstruction by an AI agent: port of quicksort_items_0023a928.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/quicksort_items_0023a928.cpp. */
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
extern Entry *FUN_00177e58(int);
extern unsigned char FUN_00248df8(Key *, Key *);
}

/* Comparator functor (empty class, passed by value). */
struct KeyLess {
    int operator()(const int &x, const int &y) const {
        Entry *eX = FUN_00177e58(x);
        Entry *eY = FUN_00177e58(y);
        int isX = (eX->type - 4U) < 2;
        int isY = (eY->type - 4U) < 2;
        if (isX != 0 && isY != 0) {
            return FUN_00248df8(&eX->key, &eY->key);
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
extern int DAT_0039dd74;
void FUN_0024b380(Iter a, Iter b, Iter c, KeyLess comp);
void FUN_0024b5d4(Iter first, Iter last, KeyLess comp);
}

inline void Bump()
{
  DAT_0039dd74 = DAT_0039dd74 + 1;
  if (DAT_0039dd74 >= 5)
    DAT_0039dd74 = -4;
}

/* Sorts indices of items by the key of the item (randomised-pivot quicksort of the C++ library). */
extern "C" void FUN_0024aac0(int *firstp, Iter last, KeyLess comp)
{
  Iter first(firstp);
  for (;;) {
    int n = last - first;
    if (n <= 1)
      return;
    if (n < 21) {
      FUN_0024b5d4(first, last, comp);
      return;
    }
    int q1 = n / 4;
    Iter m1 = first + (q1 + DAT_0039dd74 % 5);
    Bump();
    int q2 = (n * 3) / 4;
    Iter m2 = first + (q2 + DAT_0039dd74 % 5);
    Bump();
    Iter j = last - 1;
    Iter lm = j;
    FUN_0024b380(m1, m2, j, comp);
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
        FUN_0024aac0(first.p, i, comp);
        first = i;
      } else {
        FUN_0024aac0(i.p, last, comp);
        last = i;
      }
    }
  }
}
