/* HSTMATCH module=EBOOT.BIN start=0x002b3db4 end=0x002b4050 symbol=FUN_002b3db4 lang=c++ */

struct Record {
    char pad[80];
    int key;
    char pad2[100 - 84];
};

struct Pred {
    int pad;
    Record *pivot;
};

struct Iterator {
    Record *ptr;
    Iterator() {}
    Iterator(Record *p) : ptr(p) {}
};

extern "C" {
Record *FUN_002b39d8(Iterator *);
Iterator *FUN_002b42b4(Iterator *);
Iterator *FUN_002b428c(Iterator *);
int FUN_002b4278(Iterator *, Iterator *);
void FUN_002b4060(Record *, Record *);
Iterator *FUN_002b4050(Iterator *, Iterator *);
void FUN_002b3738(Record *, Record *);
int FUN_002b42a0(Pred *, Record *);
}

static inline void unguarded_partition(Iterator *ret, Iterator first, Record *last_ptr, Pred *pred) {
    Iterator last(last_ptr);
    while (true) {
        while (FUN_002b42a0(pred, FUN_002b39d8(&first)))
            FUN_002b42b4(&first);
        while (!FUN_002b42a0(pred, FUN_002b39d8(FUN_002b428c(&last)))) {
        }

        if (FUN_002b4278(&first, &last))
            break;

        FUN_002b4060(first.ptr, last.ptr);
        FUN_002b42b4(&first);
    }
    FUN_002b4050(ret, &first);
}

extern "C" void FUN_002b3db4(Iterator *ret, Iterator first, Iterator last, Pred *pred) {
    Record *s3 = first.ptr;
    Iterator *s2 = ret;
    Pred *s1 = pred;

    if (first.ptr == last.ptr) {
        s2->ptr = first.ptr;
        return;
    }

    Record *s0 = last.ptr - 1;
    int pivot_key = s1->pivot->key;
    bool b1 = (first.ptr->key < pivot_key);
    unsigned char b2 = !(s0->key < pivot_key);
    if (b1 && b2) {
        s3 = s3 + 1;
        first.ptr = s3;
        const Iterator &begin = first;
        unguarded_partition(s2, begin, s0, s1);
        return;
    }

    if (!b2) {
        if (b1) {
            do {
                s3 = s3 + 1;
                first.ptr = s3;
            } while (s3 != last.ptr && s3->key < pivot_key);
            if (s3 == last.ptr) {
                s2->ptr = s3;
                return;
            }
        }
        s0 = s0 - 1;
    } else {
        if (s3 == s0) {
            s2->ptr = s3;
            return;
        }
        for (s0 = s0 - 1; s3 != s0 && !(s0->key < pivot_key); s0 = s0 - 1) {
        }
        if (s3 == s0) {
            s2->ptr = s3;
            return;
        }
    }

    Iterator it_b(s0);
    FUN_002b3738(FUN_002b39d8(&first), FUN_002b39d8(&it_b));

    s3 = s3 + 1;
    first.ptr = s3;
    const Iterator &begin = first;
    unguarded_partition(s2, begin, s0, s1);
}
// near miss from lane ag4 (unreviewed)
// 2026-12-05: 119/167 differ (157 emitted). Transferring the 0x0027a7a0
// iterator reference, forwarded decrement result, and inverted second
// predicate improves the candidate; register colours and copies remain.
// near miss from lane terraflex-20261205 (unreviewed)
