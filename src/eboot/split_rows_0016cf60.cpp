/* HSTMATCH module=EBOOT.BIN start=0x0016cf60 end=0x0016d110 symbol=FUN_0016cf60 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define ROW_SIZE 4

struct Tag {};
struct IntVec;
struct RowVec;

extern "C" {
void FUN_001799f0(IntVec *v, unsigned n, const int &x);
void FUN_00179a70(IntVec *v, int mode);
void FUN_00179840(IntVec *v, unsigned n, const int &x, Tag tag);
void FUN_00179ad8(RowVec *v, unsigned n, const IntVec &x, Tag tag);
}

/* Vector of ints. */
struct IntVec {
    int *data;
    unsigned size;
    unsigned capacity;
    IntVec(unsigned n, const int &x) : data(0), size(0), capacity(0) { FUN_001799f0(this, n, x); }
    ~IntVec() { FUN_00179a70(this, 0); }
    int &operator[](unsigned i) { return data[i]; }
    const int &operator[](unsigned i) const { return data[i]; }
    unsigned Size() const { return size; }
    void Shrink(unsigned n) { size -= n; }
    void Resize(unsigned n, const int &x)
    {
        if (size < n) {
            FUN_00179840(this, n - size, x, Tag());
        } else if (n < size) {
            Shrink(size - n);
        }
    }
};

/* Vector of int vectors. */
struct RowVec {
    IntVec *data;
    unsigned size;
    unsigned capacity;
    IntVec &operator[](unsigned i) { return data[i]; }
    void Assign(unsigned n, const IntVec &x) { FUN_00179ad8(this, n, x, Tag()); }
};

/* Splits a list into rows of four; the last row keeps the rest. */
extern "C" void FUN_0016cf60(RowVec *rows, const IntVec *list)
{
    int size = list->size;
    int count = size / ROW_SIZE;
    int rest = size % ROW_SIZE;
    if (rest != 0) {
        count++;
    }
    {
        int zero = 0;
        IntVec row(ROW_SIZE, zero);
        rows->Assign(count, row);
    }
    for (int i = 0; i < count; i++) {
        if (i == count - 1 && rest != 0) {
            int zero = 0;
            (*rows)[i].Resize(rest, zero);
        }
        for (int j = 0; j < (*rows)[i].Size(); j++) {
            (*rows)[i][j] = (*list)[i * ROW_SIZE + j];
        }
    }
}
