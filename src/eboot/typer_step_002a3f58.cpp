/* HSTMATCH module=EBOOT.BIN start=0x002a3f58 end=0x002a41ac symbol=FUN_002a3f58 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8); exact match verified; names and types await human review. */
/* One step of the text typer: copies 1, 2 or 3 characters (control codes and UTF-8 sequences count as one)
   with the typing sound, and signals the end of the text after four idle steps. */
#pragma inline_depth(8)
struct Game {
    char pad[0x86bd0];
    int speed;
};

struct Opts {
    char pad[0x8b];
    signed char f0 : 2;
    signed char f1 : 2;
    signed char f2 : 4;
};

struct Typer {
    const char *src;
    char text[256];
    int pos;
    int count;
    unsigned char done;
};

extern "C" {
extern Game *DAT_003415a8;
extern Opts *DAT_002cfc8c;
extern int DAT_0034179c; /* sound player */
void *FUN_00011090(void *dst, const void *src, int n);
int FUN_001b1c44(int *, int);
}

static inline bool IsControl(char ch)
{
    unsigned char c = ch;
    bool r = false;
    if (c != 0 && c < 16) r = true;
    return r;
}

static inline int ControlWidth(char ch)
{
    unsigned char c = ch;
    bool ok = c != 0;
    if (ok) ok = c < 16;
    if (!ok) return 0;
    if (ch == 8) return 3;
    return 2;
}

static inline bool IsCharStart(const char *s, unsigned i)
{
    int c = s[i];
    bool r = true;
    if ((c & 0x80) && (c & 0xc0) != 0xc0) r = false;
    return r;
}

static inline int NextChar(const char *s, int n)
{
    while ((bool)s[n]) {
        n++;
        if (IsCharStart(s, n)) return n;
    }
    return n;
}

extern "C" void FUN_002a3f58(Typer *typer)
{
    if (typer->src == 0) return;
    float steps;
    switch (DAT_003415a8->speed) {
    case 0: steps = 1.0f; break;
    default:
    case 1: steps = 2.0f; break;
    case 2: steps = 3.0f; break;
    }
    if (typer->count < 4) {
        int length = 0;
        while (steps-- > 0.0f) {
            const char *s = typer->src + typer->pos;
            length = 0;
            while ((bool)s[length] && IsControl(s[length])) {
                length += ControlWidth(s[length]);
            }
            length = NextChar(s, length);
            FUN_00011090(typer->text + typer->pos, s, length);
            typer->pos += length;
            typer->text[typer->pos] = 0;
        }
        if (length < 1) typer->count++;
        else FUN_001b1c44(&DAT_0034179c, 20);
    }
    if (3 < typer->count && (DAT_002cfc8c->f1 != 0) ^ 1) {
        FUN_001b1c44(&DAT_0034179c, 19);
        typer->done = 1;
    }
}
