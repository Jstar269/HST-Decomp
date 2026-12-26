/* HSTMATCH module=hstp_trans_main.prx start=0x00067b68 end=0x00067c10 symbol=FUN_00067b68 lang=c++ */
/* Clone of src/eboot/vec_move_front_00066714.cpp (hstclone.py tag c30): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); exact match verified; names and types await human review. */
struct False {};
struct Elem { int w[3]; };
extern "C" void *FUN_00002f60(unsigned, void *);
extern "C" void FUN_00066ff0(Elem *, const Elem &);
class Buf {
public:
    Elem *data;
    unsigned size;
    unsigned capacity;
    unsigned *alloc;
    unsigned start;
};
extern "C" void FUN_00067b68(Buf *b, unsigned n, const Elem &x, False)
{
    Elem *p = b->data + b->start + b->size;
    for (; n != 0; --n) {
        Elem *q = (Elem *)FUN_00002f60(sizeof(Elem), p);
        if (q)
            FUN_00066ff0(q, x);
        ++p;
        ++b->size;
    }
}
