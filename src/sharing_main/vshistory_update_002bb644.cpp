/* HSTMATCH module=hstp_trans_main.prx start=0x002bb644 end=0x002bc2e8 symbol=FUN_002bb644 lang=c++ */
/* Clone of src/eboot/vshistory_update_002abe88.cpp (hstclone.py tag c072907): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the four parts are typed once in a shared header, and every button is read through a getter; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; StrPair is the same 24-byte string pair class as 0x2abb70; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/vshistory_parts.h"

struct EntryInfo {
    char pad0[0x1c];
    int f1c;
    void *f20;
    char pad24[0x2c - 0x24];
    int f2c;
    int f30;
};

struct HistoryEntry {
    char pad0[0x70];
    EntryInfo *p70;
};

struct Btn {
    signed char a : 2;
    signed char b : 2;
    signed char c : 2;
    signed char d : 2;
    int A() const { return a; }
    int B() const { return b; }
    int C() const { return c; }
    int D() const { return d; }
};

struct Pad {
    char pad0[0x88];
    Btn k88;
    Btn k89;
    Btn k8a;
    Btn k8b;
};

struct Glob {
    char pad0[0xc];
    int fc;
    char pad10[0x52 - 0x10];
    unsigned char f52;
};

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

extern "C" {
extern Pad *DAT_003751d4;
extern int DAT_003a9b90[];
extern char DAT_003abd2c[];
extern Glob *DAT_003daec4;
extern char DAT_003eaad8[];
extern char *DAT_003ea8e8;
extern void *DAT_003ea8ec;
extern unsigned char DAT_003eaab1;
extern char DAT_003f39a8[];
extern void *DAT_003f46a0;
StrPair FUN_00045830(const unsigned short *);
int FUN_0004587c(StrPair *);
void FUN_00011090(unsigned short *, int, int);
void FUN_000143b0(char *, const char *, const char *);
void FUN_00014a40(const char *);
void FUN_000646f4(float, float, Glob *, const Vec4 &, const Vec4 &, int, int, int);
void FUN_00108f54(void *, int);
void FUN_00111aa4(HistoryWidget *, int, int);
void FUN_00113a50(HistoryTextBox *);
void FUN_0011988c(void *, const char *, int);
void FUN_0011e940(void *, int, const char *, int, int);
int FUN_001204dc(void *);
int FUN_001205f0(void *);
void FUN_001a5d3c(HistoryEntry *);
void FUN_001bfc3c(char *, int);
void FUN_001c20b8(char *);
const char *FUN_0020d1e0(int, int, int);
void FUN_0024476c(char *);
void FUN_002b497c(const char *, char *, char *);
void FUN_002b4f7c(CommonPanel *, int, int);
void FUN_002b55cc(Page1 *, int);
void FUN_002b69a8(Page2 *, int);
void FUN_002b88d0(Page3 *, int, int);
void FUN_002b8b2c(Page3 *, bool, int);
void FUN_002bb0b8(HistoryScreen *, int);
void FUN_002bb32c(HistoryScreen *, int);
const char *FUN_002be958(char *);
void FUN_002beaa8(char *, const char *);
int FUN_002beb30(char *);
void FUN_002beba0(char *, int);
}

static inline void CloseEntry(HistoryScreen *self)
{
    self->entry_open = 0;
    Page1 *page = self->page1;
    page->menu->m1(0);
    page->active = 1;
    int choice = page->menu->choice;
    FUN_00111aa4(page->menu, choice, 0);
    if (DAT_003f46a0 != 0)
        FUN_0011988c(DAT_003f46a0, FUN_0020d1e0(18, 49, DAT_003a9b90[choice]), 0);
}

static inline void Save(HistoryScreen *self)
{
    if (FUN_001204dc(DAT_003ea8ec) == 0)
        return;
    FUN_00108f54(DAT_003ea8ec, 1);
    if (FUN_001205f0(DAT_003ea8ec) == 0) {
        Page2 *page = self->page2;
        FUN_002beba0(DAT_003ea8e8 + HISTORY_LIST_OFFSET, page->unk1668 + page->unk166c);
        page->m1();
    }
    self->saving = 0;
    Page2 *page = self->page2;
    bool ok = 0 < FUN_002beb30(DAT_003ea8e8 + HISTORY_LIST_OFFSET);
    page->list->m1(!ok);
    page->active = 1;
}

extern "C" void FUN_002bb644(HistoryScreen *self)
{
    int cur = self->tab;
    if (self->saving != 0) {
        Save(self);
        return;
    }
    if (self->entry_open != 0) {
        if (DAT_003eaab1 == 0) {
            if (self->entry->p70->f2c != 2) {
                CloseEntry(self);
            } else {
                char buf[256];
                self->text = FUN_00045830(self->name);
                FUN_000143b0(buf, DAT_003abd2c, self->text.s.c_str());
                FUN_00014a40(self->text.s.c_str());
                self->text = StrPair(buf);
                const char *name = self->text.s.c_str();
                Page1 *page = self->page1;
                FUN_002beaa8(DAT_003ea8e8 + HISTORY_LIST_OFFSET, name);
                FUN_002b497c(name, page->line1, page->line2);
                HistoryTextBox *box = page->box170;
                box->text = page->line1;
                box->unk138 = 1;
                FUN_00113a50(box);
                box = page->box174;
                box->text = page->line2;
                box->unk138 = 1;
                FUN_00113a50(box);
                CloseEntry(self);
            }
            Glob *g = DAT_003daec4;
            g->fc = 0;
            g->f52 = 0;
            FUN_00108f54(DAT_003f46a0, 0);
        }
        return;
    }
    if (DAT_003751d4->k88.A() != 0) {
        signed char cancel = DAT_003751d4->k8b.C();
        if (cancel == 0 && !(self->mode == HMODE_PAGE2 && self->sel == 1) && !(self->mode == HMODE_PAGE3_A && self->page3->unk30c5 != 0)
            && !(self->mode == HMODE_PAGE3_B && self->page3->unk30c5 != 0)) {
            if (self->top_focus != 0) {
                FUN_001c20b8(DAT_003eaad8);
                FUN_001bfc3c(DAT_003eaad8, 4);
                FUN_0024476c(DAT_003f39a8);
            } else {
                FUN_002bb0b8(self, 1);
                FUN_001bfc3c(DAT_003eaad8, 4);
            }
        } else if (DAT_003751d4->k8a.A() == 0 && self->mode != HMODE_INIT) {
            self->tab = (cur + 3) % 4;
        } else if (DAT_003751d4->k8a.B() == 0 && self->mode != HMODE_INIT) {
            self->tab = (cur + 1) % 4;
        } else if (self->top_focus != 0) {
            if (DAT_003751d4->k89.D() == 0 && self->mode != HMODE_INIT) {
                self->tab = (cur + 3) % 4;
            } else if (DAT_003751d4->k89.B() == 0 && self->mode != HMODE_INIT) {
                self->tab = (cur + 1) % 4;
            } else if (DAT_003751d4->k8b.B() == 0) {
                if ((self->mode != HMODE_PAGE2 || FUN_002beb30(DAT_003ea8e8 + HISTORY_LIST_OFFSET) > 0)
                    && (self->mode != HMODE_PAGE3_A || self->page3->rows[self->page3->NotFlag()].count > 0)
                           && (self->mode != HMODE_PAGE3_B || self->page3->rows[self->page3->NotFlag()].count > 0)) {
                    FUN_002bb0b8(self, 0);
                    FUN_001bfc3c(DAT_003eaad8, 3);
                }
            }
        } else {
            switch (self->mode) {
            case HMODE_PAGE1:
                if (DAT_003751d4->k8b.A() == 0) {
                    self->SetSel((self->sel + 1) % 2);
                    FUN_002b55cc(self->page1, self->sel);
                    FUN_001bfc3c(DAT_003eaad8, 6);
                } else if (DAT_003751d4->k8b.B() == 0 && self->entry_open == 0 && self->page1->unk884 == 13) {
                    self->text = StrPair(FUN_002be958(DAT_003ea8e8 + HISTORY_LIST_OFFSET));
                    FUN_00011090(self->name, FUN_0004587c(&self->text), 150);
                    self->label = StrPair(FUN_0020d1e0(17, 13, 3));
                    self->entry->p70->f1c = FUN_0004587c(&self->label);
                    self->entry->p70->f20 = self->name;
                    FUN_001a5d3c(self->entry);
                    self->entry->p70->f30 = 24;
                    Page1 *page = self->page1;
                    page->menu->m1(1);
                    page->active = 0;
                    self->entry_open = 1;
                    FUN_001bfc3c(DAT_003eaad8, 3);
                    FUN_000646f4(65535.0f, -1.0f, DAT_003daec4, Vec4(0.0f, 0.0f, 0.0f, 0.0f), Vec4(0.0f, 0.0f, 0.0f, 0.75f), 1, 0, 0);
                    FUN_00108f54(DAT_003f46a0, 1);
                }
                break;
            case HMODE_PAGE2:
                if (FUN_002beb30(DAT_003ea8e8 + HISTORY_LIST_OFFSET) > 0) {
                    if (DAT_003751d4->k8b.B() == 0) {
                        if (self->sel == 0) {
                            self->SetSel(1);
                            FUN_002b69a8(self->page2, self->sel);
                            FUN_002b4f7c(self->common, self->mode - 1, self->sel);
                            FUN_001bfc3c(DAT_003eaad8, 3);
                        }
                    } else if (DAT_003751d4->k8b.C() == 0) {
                        if (self->sel == 1) {
                            self->SetSel(0);
                            FUN_002b69a8(self->page2, self->sel);
                            FUN_002b4f7c(self->common, self->mode - 1, self->sel);
                            FUN_001bfc3c(DAT_003eaad8, 4);
                        }
                    } else if (DAT_003751d4->k8b.D() == 0 && self->sel == 0) {
                        FUN_0011e940(DAT_003ea8ec, 1, FUN_0020d1e0(17, 19, 0), 0, 0);
                        self->saving = 1;
                        Page2 *page = self->page2;
                        page->list->m1(1);
                        page->active = 0;
                        FUN_001bfc3c(DAT_003eaad8, 3);
                    }
                }
                break;
            case HMODE_PAGE3_A:
            case HMODE_PAGE3_B:
                if (self->page3->rows[self->page3->NotFlag()].count > 0) {
                    if (DAT_003751d4->k8b.A() == 0) {
                        self->SetSel((self->sel + 1) % 3);
                        FUN_002b88d0(self->page3, self->sel, 0);
                        FUN_002b8b2c(self->page3, self->page3->unk30c5, 1);
                        FUN_001bfc3c(DAT_003eaad8, 6);
                    } else if (cancel == 0) {
                        FUN_002b8b2c(self->page3, 0, 1);
                        FUN_002b4f7c(self->common, self->mode - 1, self->page3->unk30c5);
                        FUN_002bb0b8(self, 1);
                        FUN_001bfc3c(DAT_003eaad8, 4);
                    } else if (DAT_003751d4->k8b.D() == 0) {
                        FUN_002b8b2c(self->page3, !self->page3->unk30c5, 1);
                        FUN_002b4f7c(self->common, self->mode - 1, self->page3->unk30c5);
                        FUN_001bfc3c(DAT_003eaad8, 1);
                    }
                }
                break;
            }
        }
    }
    if (cur != self->tab) {
        FUN_002bb32c(self, self->tab + 1);
        FUN_002bb0b8(self, 1);
        FUN_001bfc3c(DAT_003eaad8, 6);
    }
    self->common->m2();
    switch (self->mode) {
    case HMODE_PAGE1:
        self->page1->m2();
        break;
    case HMODE_PAGE2:
        self->page2->m2();
        break;
    case HMODE_PAGE3_A:
        self->page3->m2();
        break;
    case HMODE_PAGE3_B:
        self->page3->m2();
        break;
    }
}
