/* HSTMATCH module=hstp_trans_main.prx start=0x00229888 end=0x00229bd4 symbol=FUN_00229888 lang=c++ helpers=FUN_001469e0@0x001469e0-0x00146eb4 */
/* Reconstruction by an AI agent: port of lobby_page_show_0021a370.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x001469e0 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
#include "hst/ground_dim.h"
enum { ELEMENTS = 31, OPTIONS = 7, PAGES = 2, SCORE_DIGITS = 7, LAST_DIGIT = 29 };

struct Element {
    char pad00[0x24];
    int cell;                 /* 0x24 */
    int cell2;                /* 0x28 */
    void SetCell(int value) { cell = value; cell2 = value; }
};

struct ElementSpec {
    int pane;
    const char *name;
    int cell;
};

struct Cursor {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void Reset();
};

struct Text;

struct LobbyInPane {
    char pad00[0x54];
    unsigned char unk54;      /* 0x54 */
    char pad55[0x64 - 0x55];
    Element *elements[ELEMENTS]; /* 0x64 */
    Text *text;               /* 0xe0 */
    Cursor *cursor;           /* 0xe4 */
    int selected;             /* 0xe8 */
    int options[OPTIONS];     /* 0xec */
    int unk108;               /* 0x108 */
    int unk10c;               /* 0x10c */
    int unk110;               /* 0x110 */
};

struct Profile {
    char pad00[0x80];
    int score;                /* 0x80 */
};

extern "C" {
extern int DAT_00397f0c[];
extern ElementSpec DAT_00398178[];
extern Profile *DAT_003ea8e8;
void FUN_00111aa4(Cursor *, int index, int mode);
const char *FUN_0020d1e0(int, int, int);
void FUN_0011988c(Text *, const char *, int);
void FUN_00108e6c(Text *, float);
void FUN_00105470(Element *, int hidden);
double FUN_0000c094(double, double);    /* pow */
}

static inline void SetElement(LobbyInPane *self, int index, int offset)
{
    self->elements[index]->SetCell(offset + DAT_00398178[index].cell);
}

extern "C" { void FUN_001469e0(DimGround *self) { DimStep(self); } }

/* Shows the chosen options, the hint of the selected one and the digits of the score. */
extern "C" void FUN_00229888(LobbyInPane *self)
{
    self->cursor->Reset();
    FUN_00111aa4(self->cursor, self->selected, 2);
    for (int i = 0; i < OPTIONS; i++)
        SetElement(self, i, self->options[i]);
    for (int i = OPTIONS; i < OPTIONS * 2; i++)
        SetElement(self, i, self->options[i - OPTIONS]);
    if (self->text) {
        FUN_0011988c(self->text, FUN_0020d1e0(18, 33, DAT_00397f0c[self->options[self->selected]]), 1);
        FUN_00108e6c(self->text, 100000.0f);
    }
    self->unk10c = 0;
    self->unk110 = 0;
    self->unk54 = 0;
    int score = DAT_003ea8e8->score;
    for (int i = 0; i < SCORE_DIGITS; i++) {
        int rest = (double)score / FUN_0000c094(10.0, i);
        int digit = rest % 10;
        int index = LAST_DIGIT - i;
        if (i != 0 && rest <= 0) {
            FUN_00105470(self->elements[index], 1);
        } else {
            FUN_00105470(self->elements[index], 0);
            SetElement(self, index, digit);
        }
    }
}
