/* HSTMATCH module=EBOOT.BIN start=0x000b74d4 end=0x000b7870 symbol=FUN_000b74d4 lang=c++ */
struct Matrix {
    float value[16];
};
struct Record {
    Matrix matrix;
    int field40;
    char unk44[12];
    Record &operator=(const Record &other) {
        matrix = other.matrix;
        field40 = other.field40;
        return *this;
    }
};
struct Iterator { Record *p; int field; };
extern "C" void FUN_000b74d4(Record **out, Record *first, Record *last,
                             const Iterator *first2, const Iterator *last2, Record *dest)
{
    Iterator end = *first2;
    Iterator current = *last2;
    if (first == last) {
        while (current.p != end.p)
            *--dest = *--current.p;
    } else if (end.p == current.p) {
        while (first < last)
            *--dest = *--last;
    } else {
        --last;
        --current.p;
        for (;;) {
            Record second = *current.p;
            Record firstValue = *last;
            if (firstValue.matrix.value[14] > second.matrix.value[14]) {
                *--dest = *last;
                if (first == last) {
                    ++current.p;
                    while (current.p != end.p)
                        *--dest = *--current.p;
                    break;
                }
                --last;
            } else {
                *--dest = *current.p;
                if (end.p == current.p) {
                    ++last;
                    while (first < last)
                        *--dest = *--last;
                    break;
                }
                --current.p;
            }
        }
    }
    *out = dest;
}
// 191/231 words, 212 differ. This reconstructs a backward merge rather
// than the unrelated vector insertion in the prior draft. Record layout,
// iterator payload, copy constructors and comparison still need evidence.
// near miss from lane terraflex-20261205 (unreviewed)
