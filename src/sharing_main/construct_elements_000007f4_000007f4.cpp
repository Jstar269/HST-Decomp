/* HSTMATCH module=hstp_trans_main.prx start=0x000007f4 end=0x000008d8 symbol=FUN_000007f4 lang=c++ */
/* Clone of src/eboot/construct_elements_000007f4.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef void (*Callback)(void *, int);
struct ArrayGuard {
    char *base;
    unsigned stride, count;
    Callback destroy;
    unsigned constructed;

    ArrayGuard(char *p, unsigned size, unsigned n, Callback dtor)
        : base(p), stride(size), count(n), destroy(dtor), constructed(0) {}
    ~ArrayGuard()
    {
        if (constructed < count && destroy) {
            char *p = base + stride * constructed;
            while (constructed) {
                p -= stride;
                destroy(p, -1);
                --constructed;
            }
        }
    }
};

extern "C" void FUN_000007f4(char *base, Callback ctor, Callback dtor, unsigned size, unsigned count)
{
    ArrayGuard guard(base, size, count, dtor);
    char *p = base;
    for (; guard.constructed < count; ++guard.constructed, p += size)
        ctor(p, 1);
}
