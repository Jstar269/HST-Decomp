/* HSTMATCH module=EBOOT.BIN start=0x00065740 end=0x000657e4 symbol=FUN_00065740 lang=c++ */
/* Reconstruction by an AI agent: port of csv_get_value_00066a84.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Node { Node *l; Node *r; unsigned parent; const char *key; int value; };
struct Iter {
    Node *n;
    Iter() {}
    Iter(const Iter &o) : n(o.n) {}
    bool operator!=(const Iter &o) const { return n != o.n; }
};
struct Tree;
extern "C" Iter FUN_00065c60(Tree *t, const char *const &key);
struct Tree {
    int pad0;
    Node *root;
    Iter find(const char *const &key) { Iter r = FUN_00065c60(this, key); return r; }
    Iter end() { Iter e; e.n = (Node *)&root; return e; }
};

struct Cell {
    virtual void d0();
    virtual int Get();
};

struct Row {
    Cell **cells;
    int count;
    int cap;
};

struct Csv {
    int pad0;
    Row *rows;      /* 0x04 */
    int numRows;    /* 0x08 */
    int pad0c;
    Tree index;     /* 0x10 */

    int GetNumRow() const { return numRows; }
    int FindRow(const char *name)
    {
        Iter it = index.find(name);
        int r;
        if (it != index.end()) r = it.n->value;
        else r = -1;
        return r;
    }
    Cell *GetCell(int row, int column)
    {
        Row *r = &rows[row];

        return r->cells[column];
    }
};

extern "C" int FUN_00065740(Csv *self, const char *name, int column)
{
    int row = self->FindRow(name);
    if (row >= 0 && column >= 0)
        return self->GetCell(row, column)->Get();
    return 0;
}
