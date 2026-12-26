/* HSTMATCH module=EBOOT.BIN start=0x00048d5c end=0x00048dd0 symbol=__dt__10C_00048d5cFv lang=c++ */
/* Reconstruction by an AI agent: port of dtor_002c7184.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct Alloc {};
extern "C" void FUN_00048e6c(void *self, int n, Alloc a);
struct Item { int x; ~Item() {} };
struct Inner {
    Item *p;
    int n;
    ~Inner() {
        FUN_00048e6c(this, n, Alloc());
        delete p;
    }
};
class C_00048d5c {
public:
    Inner inner;
    ~C_00048d5c();
};
C_00048d5c::~C_00048d5c() {
    inner.n = 0;
}
