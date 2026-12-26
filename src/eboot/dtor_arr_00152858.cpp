/* HSTMATCH module=EBOOT.BIN start=0x00152858 end=0x001528d8 symbol=__dt__10C_00152858Fv */
/* Reconstruction by an AI agent (tool not recorded; early session work from before provenance notes were recorded; it may have started from Ghidra pseudocode); exact match verified; names and types await human review. */
/* Polymorphic class owning a heap array at +0xc: free it and clear the pointer; the inline base
   destructor restores the base vtable (template instance, hsttmpl.py tag t4). Names provisional. */
class B_0030840c {
public:
    virtual void key_0030840c();
    virtual ~B_0030840c() {}
};
class C_00152858 : public B_0030840c {
public:
    virtual void key_00152858();
    char pad[0x8];
    char *buffer;
    virtual ~C_00152858();
};
C_00152858::~C_00152858() { if (buffer) { delete[] buffer; buffer = 0; } }
