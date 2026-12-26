/* HSTMATCH module=hstp_trans_main.prx start=0x002b3670 end=0x002b38c4 symbol=FUN_002b3670 lang=c++ */
/* Clone of src/eboot/typer_step_002a3f58.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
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
extern Game *DAT_003ea8e8;
extern Opts *DAT_003751d4;
extern int DAT_003eaad8; /* sound player */
void *FUN_00011090(void *dst, const void *src, int n);
int FUN_001bfc3c(int *, int);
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

extern "C" void FUN_002b3670(Typer *typer)
{
    if (typer->src == 0) return;
    float steps;
    switch (DAT_003ea8e8->speed) {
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
        else FUN_001bfc3c(&DAT_003eaad8, 20);
    }
    if (3 < typer->count && (DAT_003751d4->f1 != 0) ^ 1) {
        FUN_001bfc3c(&DAT_003eaad8, 19);
        typer->done = 1;
    }
}
