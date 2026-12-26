/* HSTMATCH module=hstp_trans_main.prx start=0x0006f5ec end=0x0006f680 symbol=FUN_0006f5ec lang=c++ */
/* Clone of src/eboot/walk_pointer_array_0006df50.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent: port of walk_pointer_array_001c8a7c.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct It {
    int *p;
    It(int *x) : p(x) {}
    It(const It &x) : p(x.p) {}
    It &operator++() { ++p; return *this; }
    int operator*() const { return *p; }
};
static inline bool operator!=(It a, It b) { return (a.p == b.p) ^ 1; }
struct View {
    int *data;
    int count;
    It begin() { return It(data); }
    It end() { return It(data + count); }
};
extern "C" View *DAT_003daf6c;
extern "C" void FUN_00051d38(int, float);
extern "C" void FUN_0006f5ec(float f)
{
    It first = DAT_003daf6c->begin();
    for (; first != DAT_003daf6c->end(); ++first) {
        int v = *first;
        if (v != 0) {
            FUN_00051d38(v, f);
        }
    }
}
