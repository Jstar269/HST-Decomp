/* HSTMATCH module=EBOOT.BIN start=0x0006df50 end=0x0006dfe4 symbol=FUN_0006df50 lang=c++ */
/* Reconstruction by an AI agent: port of walk_pointer_array_001c8a7c.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/sharing_main/walk_pointer_array_001c8a7c.cpp. */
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
extern "C" View *DAT_00331c2c;
extern "C" void FUN_00051398(int, float);
extern "C" void FUN_0006df50(float f)
{
    It first = DAT_00331c2c->begin();
    for (; first != DAT_00331c2c->end(); ++first) {
        int v = *first;
        if (v != 0) {
            FUN_00051398(v, f);
        }
    }
}
