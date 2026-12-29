/* HSTMATCH module=hstp_trans_main.prx start=0x0006f5ec end=0x0006f680 symbol=FUN_0006f5ec lang=c++ */
/* Reconstruction by an AI agent: port of walk_pointer_array_001c8a7c.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224s4, Claude Sonnet 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): a plain iterator loop, and operator!= written as the negation of the comparison; exact match verified; names and types await human review. */
/* Calls FUN_00051d38 with the given number for every entry of the array that is not 0. */

/* Position in the array. */
struct It {
    int *p;
    It(int *x) : p(x) {}
    It(const It &x) : p(x.p) {}
    int &operator*() const { return *p; }
    It &operator++() { ++p; return *this; }
};
inline bool operator!=(It a, It b) { return !(a.p == b.p); }

struct View {
    int *data;
    int count;
    It begin() { return It(data); }
    It end() { return It(data + count); }
};

extern "C" {
extern View *DAT_003daf6c;
void FUN_00051d38(int, float);
}

extern "C" void FUN_0006f5ec(float f)
{
    for (It it = DAT_003daf6c->begin(); it != DAT_003daf6c->end(); ++it) {
        if (*it != 0)
            FUN_00051d38(*it, f);
    }
}
