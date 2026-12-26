/* HSTMATCH module=EBOOT.BIN start=0x0022da30 end=0x0022dd04 symbol=FUN_0022da30 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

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
void FUN_00190880(Wide *, const Wide *);
void FUN_000462a0(Wide *, int);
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
        FUN_000462a0(&w, -1);
        FUN_00004138(&s, 0);
    }
    StrPair &operator=(const StrPair &o)
    {
        FUN_00003e04(&s, &o.s);
        FUN_00190880(&w, &o.w);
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
extern const char DAT_002f3538[];   /* "" */
extern unsigned char DAT_00341771;
extern Profile *DAT_003415a8;
extern Dialog *DAT_003415ac;
extern Input *DAT_003415d4;
int FUN_00014934(const char *, const char *);
void FUN_000143b0(char *, const char *, ...);
char *FUN_000149a8(char *, const char *);
StrPair FUN_00045730(const unsigned short *);
void FUN_00103628(Dialog *, int);
void FUN_00115088(Dialog *, int, const char *, int, int);
bool FUN_001155c0(Dialog *);
int FUN_001156d4(Dialog *);
Entry *FUN_00190830(Input *);
const unsigned short *FUN_0019083c(Input *);
const char *FUN_001fea10(int, int, int);
void FUN_0022d848(NameScreen *, int);
void FUN_0022fcdc(NameScreen *, int);
int FUN_002add24(const unsigned short *);
}

/* Waits for the name typed at the keyboard, asks whether it is right and stores it in the profile. */
extern "C" void FUN_0022da30(NameScreen *self)
{
    Entry *entry = FUN_00190830(DAT_003415d4);
    if (FUN_00014934(self->text.s.c_str(), DAT_002f3538) != 0) {
        if (FUN_001155c0(DAT_003415ac)) {
            FUN_00103628(DAT_003415ac, 1);
            if (FUN_001156d4(DAT_003415ac) == 0) {
                self->text = FUN_00045730(FUN_0019083c(DAT_003415d4));
                FUN_000149a8(DAT_003415a8->name, self->text.s.c_str());
                FUN_0022fcdc(self, 0);
            } else {
                FUN_0022d848(self, 0);
            }
        }
    } else if (!DAT_00341771) {
        if (entry->keyboard->state != KEYBOARD_DONE) {
            FUN_0022fcdc(self, 0);
        } else if (*FUN_0019083c(DAT_003415d4) == 0 || FUN_002add24(FUN_0019083c(DAT_003415d4))) {
            FUN_0022fcdc(self, 0);
        } else {
            char buffer[256];
            self->text = FUN_00045730(FUN_0019083c(DAT_003415d4));
            self->name = FUN_00045730(FUN_0019083c(DAT_003415d4));
            const char *name = self->text.s.c_str();
            FUN_000143b0(buffer, FUN_001fea10(17, 13, 1), name);
            self->text = StrPair(buffer);
            FUN_00115088(DAT_003415ac, 1, self->text.s.c_str(), 0, 0);
        }
    }
}
