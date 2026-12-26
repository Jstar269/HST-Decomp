/* HSTMATCH module=hstp_trans_main.prx start=0x0006594c end=0x00065ab8 symbol=FUN_0006594c lang=c++ */
/* Clone of src/eboot/value_table_clear_00064a88.cpp (hstclone.py tag r28b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane om1); exact match verified; names and types await human review. */
/* Deletes every value in every row of a text table, empties the row vector and gives its memory back (shrink to
   fit). */
#pragma inline_depth(8)
struct Tag {};
class Value {
public:
    virtual ~Value();
};
struct ValueRow {
    Value **data;
    int size;
    unsigned capacity;
};
struct RowVector;
extern "C" {
void FUN_00067224(RowVector *rows, int count, Tag);
void FUN_00066edc(RowVector *rows, ValueRow *first, ValueRow *last, Tag);
void FUN_000673f4(RowVector *rows, short flag);
}
template <class T> struct Iter {
    T *p;
    Iter(T *q) : p(q) {}
};
template <class T> inline bool Equal(const T *a, const T *b) { return a == b; }
template <class T> inline bool Differ(const T *a, const T *b) { return !Equal(a, b); }
template <class T> inline void Exchange(T &a, T &b) { T t = a; a = b; b = t; }
struct RowVector {
    ValueRow *data;
    int size;
    unsigned capacity;
    RowVector(const RowVector &other) : data(0), size(0), capacity(0) { Tag tag; FUN_00066edc(this, other.data, other.data + other.size, tag); }
    ~RowVector() { FUN_000673f4(this, 0); }
    ValueRow *Begin() { return data; }
    ValueRow *End() { return data + size; }
    void Clear(Tag, int n) { FUN_00067224(this, n, Tag()); }
    void Swap(RowVector &other)
    {
        Exchange(capacity, other.capacity);
        Exchange(data, other.data);
        Exchange(size, other.size);
    }
    void Shrink() { RowVector copy(*this); copy.Swap(*this); }
};
struct ValueTable {
    char pad00[4];
    RowVector rows; /* 0x04 */
};

extern "C" void FUN_0006594c(ValueTable *self)
{
    for (ValueRow *row = self->rows.Begin(); Differ(row, self->rows.End()); row++) {
        for (Value **value = row->data; Differ(value, row->data + row->size); value++)
            delete *value;
    }
    self->rows.Clear(Tag(), self->rows.size);
    self->rows.Shrink();
}
