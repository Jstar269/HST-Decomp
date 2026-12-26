/* HSTMATCH module=hstp_trans_main.prx start=0x00249c14 end=0x0024a9a4 symbol=FUN_00249c14 lang=c++ */
/* Reconstruction by an AI agent: port of option_input_00239a7c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/pad_state.h"

struct Box {
    int x, y, w, h;
} __attribute__((aligned(16)));

struct Pages {
    char pad[0x14];
};

struct RecordScreen {
    char pad0000[0x40];
    int state;                          /* 0x0040 */
    int next;                           /* 0x0044 */
    int unk48;
    u8 music;                           /* 0x004c */
    char pad004d[3];
    Pages pages;                        /* 0x0050 */
    char pad0064[0x17a4 - 0x64];
    unsigned repeat[4];                 /* 0x17a4 left, right, up, down */
    char pad17b4[0x17c4 - 0x17b4];
    unsigned repeatL;                   /* 0x17c4 */
    unsigned repeatR;                   /* 0x17c8 */
    int heldUp[5];                      /* 0x17cc */
    int heldDown[5];                    /* 0x17e0 */
    int row;                            /* 0x17f4 */
    int row0;                           /* 0x17f8 */
    int blink;                          /* 0x17fc */
    int row1;                           /* 0x1800 */
    int row2;                           /* 0x1804 */
    int cursor;                         /* 0x1808 */
    int index;                          /* 0x180c */
    int scroll;                         /* 0x1810 */
    int sorted;                         /* 0x1814 */
    char pad1818[0x1830 - 0x1818];
    int count;                          /* 0x1830 */
    char pad1834[0x1850 - 0x1834];
    int ticks;                          /* 0x1850 */
    int frame;                          /* 0x1854 */
    char pad1858[0x18d4 - 0x1858];
    char table[4];                      /* 0x18d4 */
};

extern "C" {
extern PadState *DAT_003751d4;
extern const char DAT_0039dd44[];       /* "ScrollDankaiTime" */
extern const char DAT_0039dd58[];       /* "ScrollTimeFast" */
extern const char DAT_0039dd68[];       /* "ScrollTime" */
extern void *DAT_003daec4;
extern char DAT_003eaad8[];
int FUN_0001e6b0(PadState *, unsigned *, unsigned, int, unsigned);
void FUN_000646f4(float, float, void *, void *, void *, int, int, int);
unsigned FUN_00066a84(void *, const char *, int);
void FUN_001bfc3c(void *, int);
void FUN_001c2130(void *, float);
int FUN_0020d55c(int, int, int, int);
void FUN_0020d594(int *, int *, int, int, int, int);
void FUN_00249a24(RecordScreen *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
void FUN_0024c700(Pages *);
void FUN_0024c74c(Pages *, int);
void FUN_0024c7a8(Pages *, int);
void FUN_0024c804(Pages *, int);
void FUN_0024c860(Pages *);
void FUN_0024c8b4(Pages *);
void FUN_0024d848(Pages *, int);
void FUN_0024dc50(Pages *, int);
void FUN_0024df3c(Pages *, int);
void FUN_0024dfa0(Pages *, int);
void FUN_0024e004(Pages *, int, int);
void FUN_0024e55c(Pages *, int, unsigned);
}

static inline int Step(const int &c, int s, int w, unsigned n) { return FUN_0020d55c(c, s, w, n); }

static inline bool Any(const int *held)
{
    for (int i = 0; i < 3; i++) {
        if (held[i] == 0)
            return true;
    }
    return false;
}

static inline void ToggleKind(RecordScreen *self)
{
    FUN_001bfc3c(DAT_003eaad8, 6);
    self->blink++;
    if (self->blink >= 2)
        self->blink = 0;
    self->ticks = 0;
    FUN_0024dc50(&self->pages, self->blink);
}

static inline void Up(int &row, int last, const u8 &wrap)
{
    if (row > 0)
        row--;
    else if (wrap)
        row = last;
}

static inline void Down(int &row, int last, const u8 &wrap)
{
    if (row < last)
        row++;
    else if (wrap)
        row = 0;
}

static inline void ShowRow(RecordScreen *self)
{
    FUN_001bfc3c(DAT_003eaad8, 1);
    self->ticks = 0;
    self->blink = 0;
    FUN_0024c8b4(&self->pages);
}

static inline void Back(RecordScreen *self)
{
    FUN_001bfc3c(DAT_003eaad8, 4);
    self->next = 2;
    FUN_0024c700(&self->pages);
}

static inline void ScrollUp(RecordScreen *self)
{
    int index = self->index;
    int scroll = self->scroll;
    self->index = Step(self->index, -1, 0, self->count);
    if (self->index != index) {
        FUN_001bfc3c(DAT_003eaad8, 1);
        FUN_0020d594(&self->cursor, &self->scroll, self->count, 9, -1, 0);
        if (self->scroll < scroll) {
            self->next = 7;
            if (self->repeat[2] > FUN_00066a84(self->table, DAT_0039dd44, 1))
                FUN_0024e55c(&self->pages, -1, FUN_00066a84(self->table, DAT_0039dd58, 1));
            else
                FUN_0024e55c(&self->pages, -1, FUN_00066a84(self->table, DAT_0039dd68, 1));
        } else {
            FUN_0024e004(&self->pages, 1, 0);
        }
    }
}

static inline void ScrollDown(RecordScreen *self)
{
    int index = self->index;
    int scroll = self->scroll;
    self->index = Step(self->index, 1, 0, self->count);
    if (self->index != index) {
        FUN_001bfc3c(DAT_003eaad8, 1);
        FUN_0020d594(&self->cursor, &self->scroll, self->count, 9, 1, 0);
        if (self->scroll > scroll) {
            self->next = 7;
            if (self->repeat[3] > FUN_00066a84(self->table, DAT_0039dd44, 1))
                FUN_0024e55c(&self->pages, 1, FUN_00066a84(self->table, DAT_0039dd58, 1));
            else
                FUN_0024e55c(&self->pages, 1, FUN_00066a84(self->table, DAT_0039dd68, 1));
        } else {
            FUN_0024e004(&self->pages, 1, 0);
        }
    }
}

/* Moves through the rows of the record screen, by state. */
extern "C" void FUN_00249c14(RecordScreen *self)
{
    switch (self->state) {
    case 2: {
        int before = self->row;
        u8 left, right, up, down, newLeft, newRight, newUp, newDown;
        FUN_00249a24(self, &left, &right, &up, &down, &newLeft, &newRight, &newUp, &newDown);
        bool enter = false;
        if (DAT_003751d4->byte8b.st1 == 0 || DAT_003751d4->byte89.st1 == 0)
            enter = true;
        if (DAT_003751d4->byte8b.st2 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 4);
            self->next = 9;
            Box to;
            Box from;
            from.x = 0;
            from.y = 0;
            from.w = 0;
            from.h = 0;
            to.x = 0;
            to.y = 0;
            to.w = 0;
            to.h = 0;
            FUN_000646f4(65535.0f, -1.0f, DAT_003daec4, &to, &from, 10, 0, 0);
            if (self->music)
                FUN_001c2130(DAT_003eaad8, 1.0f / 3.0f);
        } else if (enter) {
            FUN_001bfc3c(DAT_003eaad8, 3);
            switch (self->row) {
            case 0:
                self->next = 3;
                FUN_0024c74c(&self->pages, self->row0);
                break;
            case 1:
                self->next = 4;
                FUN_0024c7a8(&self->pages, self->row1);
                break;
            case 2:
                self->next = 5;
                FUN_0024c804(&self->pages, self->row2);
                break;
            case 3:
                self->next = 6;
                FUN_0024c860(&self->pages);
                break;
            }
        } else if (DAT_003751d4->byte8b.st0 == 0) {
            switch (self->row) {
            case 0:
                ToggleKind(self);
                break;
            case 3:
                FUN_001bfc3c(DAT_003eaad8, 6);
                self->sorted ^= 1;
                FUN_0024e004(&self->pages, 0, 0);
                break;
            }
        } else if (up) {
            Up(self->row, 3, newUp);
            if (self->row != before)
                ShowRow(self);
        } else if (down) {
            Down(self->row, 3, newDown);
            if (self->row != before)
                ShowRow(self);
        }
        break;
    }
    case 3: {
        int before = self->row0;
        u8 left, right, up, down, newLeft, newRight, newUp, newDown;
        FUN_00249a24(self, &left, &right, &up, &down, &newLeft, &newRight, &newUp, &newDown);
        bool back = false;
        if (DAT_003751d4->byte8b.st2 == 0 || DAT_003751d4->byte89.st3 == 0)
            back = true;
        if (back) {
            Back(self);
        } else if (DAT_003751d4->byte8b.st0 == 0) {
            ToggleKind(self);
        } else if (up) {
            Up(self->row0, 3, newUp);
            if (self->row0 != before) {
                FUN_001bfc3c(DAT_003eaad8, 1);
                FUN_0024d848(&self->pages, self->row0);
            }
        } else if (down) {
            Down(self->row0, 3, newDown);
            if (self->row0 != before) {
                FUN_001bfc3c(DAT_003eaad8, 1);
                FUN_0024d848(&self->pages, self->row0);
            }
        }
        break;
    }
    case 4: {
        int before = self->row1;
        u8 left, right, up, down, newLeft, newRight, newUp, newDown;
        FUN_00249a24(self, &left, &right, &up, &down, &newLeft, &newRight, &newUp, &newDown);
        bool back = false;
        if (DAT_003751d4->byte8b.st2 == 0 || DAT_003751d4->byte89.st3 == 0)
            back = true;
        if (back) {
            Back(self);
        } else if (up) {
            Up(self->row1, 7, newUp);
            if (self->row1 != before) {
                FUN_001bfc3c(DAT_003eaad8, 1);
                FUN_0024df3c(&self->pages, self->row1);
            }
        } else if (down) {
            Down(self->row1, 7, newUp);
            if (self->row1 != before) {
                FUN_001bfc3c(DAT_003eaad8, 1);
                FUN_0024df3c(&self->pages, self->row1);
            }
        }
        break;
    }
    case 5: {
        int before = self->row2;
        u8 left, right, up, down, newLeft, newRight, newUp, newDown;
        FUN_00249a24(self, &left, &right, &up, &down, &newLeft, &newRight, &newUp, &newDown);
        bool back = false;
        if (DAT_003751d4->byte8b.st2 == 0 || DAT_003751d4->byte89.st3 == 0)
            back = true;
        if (back) {
            Back(self);
        } else if (up) {
            Up(self->row2, 0, newUp);
            if (self->row2 != before) {
                FUN_001bfc3c(DAT_003eaad8, 1);
                FUN_0024dfa0(&self->pages, self->row2);
            }
        } else if (down) {
            Down(self->row2, 0, newUp);
            if (self->row2 != before) {
                FUN_001bfc3c(DAT_003eaad8, 1);
                FUN_0024dfa0(&self->pages, self->row2);
            }
        }
        break;
    }
    case 6: {
        u8 left, right, up, down, newLeft, newRight, newUp, newDown;
        FUN_00249a24(self, &left, &right, &up, &down, &newLeft, &newRight, &newUp, &newDown);
        FUN_0001e6b0(DAT_003751d4, &self->repeatL, 0x100, 2, 9);
        FUN_0001e6b0(DAT_003751d4, &self->repeatR, 0x200, 2, 9);
        bool back = false;
        if (self->frame > 0) {
            if (DAT_003751d4->byte8b.st2 == 0)
                back = true;
            else if (DAT_003751d4->byte89.st3 == 0)
                back = true;
            if (back) {
                Back(self);
            } else if (DAT_003751d4->byte8b.st0 == 0) {
                FUN_001bfc3c(DAT_003eaad8, 6);
                self->sorted ^= 1;
                FUN_0024e004(&self->pages, 1, 0);
            } else if ((unsigned)DAT_003751d4->byte89.st0 < 2) {
                if (self->cursor <= 0) {
                    if ((unsigned)DAT_003751d4->byte89.st0 < 2 && !Any(self->heldUp))
                        ScrollUp(self);
                } else if (up) {
                    ScrollUp(self);
                }
            } else if ((unsigned)DAT_003751d4->byte89.st2 < 2) {
                if (self->cursor >= 8) {
                    if ((unsigned)DAT_003751d4->byte89.st2 < 2 && !Any(self->heldDown))
                        ScrollDown(self);
                } else if (down) {
                    ScrollDown(self);
                }
            }
        }
        self->frame++;
        self->frame %= 1000;
        break;
    }
    }
}
