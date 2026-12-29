/* HSTMATCH module=EBOOT.BIN start=0x0006df50 end=0x0006dfe4 symbol=FUN_0006df50 lang=c++ */
/* Clone of src/sharing_main/walk_pointer_array_0006f5ec.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): a plain iterator loop, and operator!= written as the negation of the comparison; exact match verified; names and types await human review. */
/* Calls FUN_00051398 with the given number for every entry of the array that is not 0. */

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
extern View *DAT_00331c2c;
void FUN_00051398(int, float);
}

extern "C" void FUN_0006df50(float f)
{
    for (It it = DAT_00331c2c->begin(); it != DAT_00331c2c->end(); ++it) {
        if (*it != 0)
            FUN_00051398(*it, f);
    }
}
