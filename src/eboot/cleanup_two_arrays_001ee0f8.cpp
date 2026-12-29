/* HSTMATCH module=EBOOT.BIN start=0x001ee0f8 end=0x001ee200 symbol=FUN_001ee0f8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (started from the near-miss wip of lane ds1); corrected by an AI agent (Claude Code, claude-opus-5-6): two arrays of records, each emptied from the back by Release; exact match verified; names and types await human review. */

struct VB { int pad; };
struct VC : VB { virtual ~VC(); };

struct Rec {
    void *a;
    void *b;
    VC *c;
    void Release();
};

struct X {
    Rec front[10];
    Rec back[10];
};

extern "C" void FUN_0005d818(void *p, int flag);
extern "C" void FUN_00055e48(void *p, int flag);

inline void Rec::Release()
{
    if (c) {
        delete c;
        c = 0;
    }
    if (b) {
        FUN_0005d818(b, 1);
        b = 0;
    }
    if (a) {
        FUN_00055e48(a, 1);
        a = 0;
    }
}

extern "C" void FUN_001ee0f8(X *self)
{
    for (int i = 9; i >= 0; i--)
        self->front[i].Release();
    for (int j = 9; j >= 0; j--)
        self->back[j].Release();
}
