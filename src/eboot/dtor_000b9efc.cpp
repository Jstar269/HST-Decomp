/* HSTMATCH module=EBOOT.BIN start=0x000b9efc end=0x000b9f78 symbol=__dt__10D_000b9efcFv */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); exact match verified; names and types await human review. */
/* Four-level polymorphic hierarchy with empty virtual destructors (extends the three-level chain of dtor_000b7d6c.cpp by one derived class): each level restores its own vtable (0x3072d4, 0x30731c, 0x307388, 0x3073ac) before the deleting tail; the inner destructors are inline so each keeps its own `if (this)`. The key functions keep the vtables out of this unit. Names provisional. */
class A_003073ac { public: virtual void key_003073ac(); virtual ~A_003073ac() {} };
class B_00307388 : public A_003073ac { public: virtual void key_00307388(); virtual ~B_00307388() {} };
class C_000b7d6c : public B_00307388 { public: virtual void key_000b7d6c(); virtual ~C_000b7d6c() {} };
class D_000b9efc : public C_000b7d6c { public: virtual void key_000b9efc(); virtual ~D_000b9efc(); };
D_000b9efc::~D_000b9efc() {}
