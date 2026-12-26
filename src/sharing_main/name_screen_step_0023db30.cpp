/* HSTMATCH module=hstp_trans_main.prx start=0x0023db30 end=0x0023de04 symbol=FUN_0023db30 lang=c++ */
/* Reconstruction by an AI agent: port of name_screen_step_0022da30.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

/* A string of up to 11 characters in place, or one on the heap when bit 0 is set. */
struct Str {
    union {
        struct { unsigned flags, size; const char *data; } heap;
        struct { char flags; char text[11]; } small;
    } u;
    const char *c_str() const { return u.heap.flags & 1 ? u.heap.data : u.small.text; }
};

struct Wide {
    unsigned flags, size;
    const unsigned short *data;
};

extern "C" {
void FUN_000031f0(Str *, const char *);
void FUN_00003e04(Str *, const Str *);
void FUN_00004138(Str *, int);
void FUN_0019d090(Wide *, const Wide *);
void FUN_000463a0(Wide *, int);
}

/* A string and the wide string it is converted to. */
struct StrPair {
    Str s;
    Wide w;
    StrPair(const char *text)
    {
        FUN_000031f0(&s, text);
        unsigned *p = &w.flags;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
    }
    ~StrPair()
    {
        FUN_000463a0(&w, -1);
        FUN_00004138(&s, 0);
    }
    StrPair &operator=(const StrPair &o)
    {
        FUN_00003e04(&s, &o.s);
        FUN_0019d090(&w, &o.w);
        return *this;
    }
};

enum { KEYBOARD_DONE = 2 };

struct Keyboard {
    char pad00[0x2c];
    int state;                /* 0x2c */
};

struct Entry {
    char pad00[0x70];
    Keyboard *keyboard;       /* 0x70 */
};

struct Profile {
    char pad00[0x20];
    char name[0x20];          /* 0x20 */
};

struct NameScreen {
    char pad00[0x58];
    StrPair name;             /* 0x58 */
    StrPair text;             /* 0x70 */
    StrPair title;            /* 0x88 */
};

struct Dialog;
struct Input;

extern "C" {
extern const char DAT_0039bdfc[];   /* "" */
extern unsigned char DAT_003eaab1;
extern Profile *DAT_003ea8e8;
extern Dialog *DAT_003ea8ec;
extern Input *DAT_003ea914;
int FUN_00014934(const char *, const char *);
void FUN_000143b0(char *, const char *, ...);
char *FUN_000149a8(char *, const char *);
StrPair FUN_00045830(const unsigned short *);
void FUN_00108f54(Dialog *, int);
void FUN_0011fe78(Dialog *, int, const char *, int, int);
bool FUN_001204dc(Dialog *);
int FUN_001205f0(Dialog *);
Entry *FUN_0019d040(Input *);
const unsigned short *FUN_0019d04c(Input *);
const char *FUN_0020d1e0(int, int, int);
void FUN_0023d948(NameScreen *, int);
void FUN_0023fddc(NameScreen *, int);
int FUN_002bd54c(const unsigned short *);
}

/* Waits for the name typed at the keyboard, asks whether it is right and stores it in the profile. */
extern "C" void FUN_0023db30(NameScreen *self)
{
    Entry *entry = FUN_0019d040(DAT_003ea914);
    if (FUN_00014934(self->text.s.c_str(), DAT_0039bdfc) != 0) {
        if (FUN_001204dc(DAT_003ea8ec)) {
            FUN_00108f54(DAT_003ea8ec, 1);
            if (FUN_001205f0(DAT_003ea8ec) == 0) {
                self->text = FUN_00045830(FUN_0019d04c(DAT_003ea914));
                FUN_000149a8(DAT_003ea8e8->name, self->text.s.c_str());
                FUN_0023fddc(self, 0);
            } else {
                FUN_0023d948(self, 0);
            }
        }
    } else if (!DAT_003eaab1) {
        if (entry->keyboard->state != KEYBOARD_DONE) {
            FUN_0023fddc(self, 0);
        } else if (*FUN_0019d04c(DAT_003ea914) == 0 || FUN_002bd54c(FUN_0019d04c(DAT_003ea914))) {
            FUN_0023fddc(self, 0);
        } else {
            char buffer[256];
            self->text = FUN_00045830(FUN_0019d04c(DAT_003ea914));
            self->name = FUN_00045830(FUN_0019d04c(DAT_003ea914));
            const char *name = self->text.s.c_str();
            FUN_000143b0(buffer, FUN_0020d1e0(17, 13, 1), name);
            self->text = StrPair(buffer);
            FUN_0011fe78(DAT_003ea8ec, 1, self->text.s.c_str(), 0, 0);
        }
    }
}
