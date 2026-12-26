/* HSTMATCH module=hstp_trans_main.prx start=0x001bd8b0 end=0x001bdbf8 symbol=FUN_001bd8b0 lang=c++ */
/* Reconstruction by an AI agent: port of face_voice_001b0130.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_00390e3c[];
extern const char DAT_00391030[];
extern const char DAT_00390e78[];
extern "C" void FUN_001bd5cc(const char *, ...);
struct VoiceKey {
    char *key;
    int base;
    int base_doubles;
    int step;
    int num_off;
    int wide_off;
};

struct Game {
    char pad[0x45];
    unsigned char singles;
};

struct Face {
    int sounds[0x768 / 4];
    int voice[(0x798 - 0x768) / 4];
    unsigned char wide[4];
    int sel;
    int sel_alt;
};

extern "C" {
extern VoiceKey DAT_00391000[];
extern Game *DAT_003e1e84;
extern char DAT_003b7ebc[];
extern char DAT_00391054[];
extern char DAT_00391078[];
extern char DAT_0039107c[];
extern char DAT_002d66ac[];
extern char DAT_002d66b0[];
void FUN_001bdec0(Face *);
unsigned int FUN_00014a40(const char *);
void FUN_000149a8(char *, const char *);
int FUN_001bf768(int);
void FUN_0001c5f4(void *, char *, ...);
int FUN_00014a58(const char *, const char *, unsigned int);
void FUN_000111c0(char *, const char *, int);
int FUN_0000d644(const char *);
void FUN_001be964(Face *, int, int, int, int);
void FUN_0001c73c(void *);
}

static inline void Clear(char *p, int n)
{
    if (p != 0) {
        do {
            *p++ = 0;
        } while (--n != 0);
    }
}

static inline bool In(int v, int lo, int hi)
{
    return lo <= v && v < hi;
}

static inline void Copy(char *dst, const char *b, const char *e)
{
    FUN_000111c0(dst, b, e - b);
}

extern "C" void FUN_001bd8b0(Face *self, int idx, char *name, int var)
{
    if (!(idx >= 0 && idx < 4)) { FUN_001bd5cc(DAT_00390e3c, DAT_00391030, DAT_00390e78, 2500); for (;;) {} }
        unsigned char wide;
    int id;
    unsigned int i;
    VoiceKey *e;
    if (self->voice[idx] != 0)
        FUN_001bdec0(self);
    if (name == 0 || FUN_00014a40(name) < 2)
        return;
    if (!(var >= 0 && var < 10))
        var = 0;
    char buf[64];
    FUN_000149a8(buf, name);
    if (buf[FUN_00014a40(buf) - 1] == '*') {
        char c = var + 'a';
        buf[FUN_00014a40(buf) - 1] = c;
    }
    int sel = self->sel;
    if (sel < 0)
        sel = self->sel_alt;
    char *suffix;
    if (FUN_001bf768(sel) != 0)
        suffix = DAT_002d66b0;
    else
        suffix = DAT_002d66ac;
    char *prefix;
    if (DAT_003e1e84 != 0 && DAT_003e1e84->singles == 0)
        prefix = DAT_00391078;
    else
        prefix = DAT_0039107c;
    FUN_0001c5f4(DAT_003b7ebc, DAT_00391054, prefix, buf, suffix);
    id = 474;
    wide = 0;
    i = 0;
    e = DAT_00391000;
    for (; i < 2; i++, e++) {
        if (FUN_00014a58(name, e->key, FUN_00014a40(e->key)) == 0) {
            char num[4];
            Clear(num, 4);
            Copy(num, name + e->num_off, name + e->num_off + 2);
            int base;
            if (DAT_003e1e84 != 0 && DAT_003e1e84->singles == 0)
                base = e->base_doubles;
            else
                base = e->base;
            id = base + e->step * FUN_0000d644(num);
            id += var;
            if (i == 1) {
                if (name[e->wide_off] == 'w')
                    id += 30;
                wide = 1;
            }
            break;
        }
    }
    if (!(id >= 195 && id <= 224) && !(id >= 225 && id <= 254) && !(id >= 255 && id <= 300) && !(id >= 301 && id <= 346))
        id = 225;
    FUN_001be964(self, id, 0, 0, 0);
    self->voice[idx] = self->sounds[id];
    self->wide[idx] = wide;
    FUN_0001c73c(DAT_003b7ebc);
}
