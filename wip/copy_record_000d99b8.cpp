/* HSTMATCH module=EBOOT.BIN start=0x000d99b8 end=0x000d9a00 symbol=FUN_000d99b8 lang=c++ */
/* Typed reconstruction; 10 differing words; names and types await human review. */
struct Element { short a, b, c; };
struct Vector { Element *data; int size; int capacity; };
struct Record { short value; Vector elements; };
struct InputTag {};
struct ForwardTag : InputTag {};
extern "C" void FUN_000d9ccc(Vector *, Element *, Element *, ForwardTag);

extern "C" void FUN_000d99b8(Record *out, short value, const Vector *src)
{
    int count = src->size;
    out->value = value;
    out->elements.data = 0;
    out->elements.size = 0;
    out->elements.capacity = 0;
    FUN_000d9ccc(&out->elements, src->data, src->data + count, ForwardTag());
}

// 2026-12-05: derived empty tag replaces the prior uninitialized-byte probe.
// Ten words differ in load/store/shift scheduling and the saved-return-address store.
// An inline vector initialization helper produced the same 10-word residue.
// near miss from lane terraflex-20261205 (unreviewed)
