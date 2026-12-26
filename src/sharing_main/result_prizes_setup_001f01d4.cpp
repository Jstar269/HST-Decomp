/* HSTMATCH module=hstp_trans_main.prx start=0x001f01d4 end=0x001f0520 symbol=FUN_001f01d4 lang=c++ */
/* Reconstruction by an AI agent: port of result_prizes_setup_001e1fb0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_003938fc[];
extern const char DAT_00393e04[];
extern const char DAT_00393934[];
extern "C" void FUN_001eb3b8(const char *, ...);
struct Prize {
    int kind;
    int id;
    int extra;
};

struct Save {
    char pad[0x12e0];
    Prize prizes[10];
    char pad1358[0x1368 - 0x1358];
    int f1368;
};

struct Board {
    char pad[0x170];
    int f170;
};

struct Result {
    char pad00[0x1958];
    void *layout;
    void *layout2;
    void *panes[3];
    char items[0x1aac - 0x196c];
    char item1[0x1ab8 - 0x1aac];
    char item3[0x1adc - 0x1ab8];
    void *prize_panes[(0x1b34 - 0x1adc) / 4];
    char anim1b34[0x1bc0 - 0x1b34];
    char anim1bc0[0x1c4c - 0x1bc0];
    char anim1c4c[0x1cd8 - 0x1c4c];
    char anim1cd8[0x1d64 - 0x1cd8];
    Board *board;
};

extern "C" {
extern char DAT_003b7ebc[];
extern char DAT_00393d84[];
extern char DAT_00393db4[];
extern char DAT_00393dd8[];
extern char *DAT_00393b54[];
extern char DAT_002d85d8[];
extern char DAT_002d87e8[];
extern char DAT_002d880c[];
extern char DAT_00393e10[];
extern char DAT_00393e40[];
extern char DAT_00393c30[];
extern char DAT_00393e74[];
extern char DAT_00393e78[];
extern char DAT_00393e80[];
void FUN_00109a44(void *, void *, int);
void FUN_0001c73c(void *);
void FUN_0001c684(void *, int, char *);
void FUN_00108e6c(void *, float);
void FUN_001090f4(void *, int);
void *FUN_00000bcc(unsigned int);
Board *FUN_0022cd38(void *);
Save *FUN_001fc5c8(void);
void FUN_0022d848(Board *, int);
void FUN_00225e94(void **, void *, char **, int);
void FUN_00225f18(void *, void **, void *, int);
void FUN_00225fb4(void *, void **, void *, int);
void FUN_00226050(void *, void **, void *, int);
void FUN_0001c5f4(void *, char *, int);
void *FUN_00065884(void *);
void FUN_00065ab8(void *, char *, int, char *);
void *FUN_000661a8(void *, int, int);
void *FUN_00014d64(void *, char *);
void FUN_000143b0(char *, char *, ...);
void FUN_000111c0(void *, char *, int);
void *FUN_0010873c(void *);
void FUN_00109b08(void *, void *, char *, int);
void FUN_00226820(void *, void *);
void FUN_002267ac(void *, void *);
}

extern "C" void FUN_001f01d4(Result *self)
{
    FUN_00109a44(self->layout2, DAT_00393d84, 0);
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0001c684(DAT_003b7ebc, 1, DAT_00393db4);
    FUN_00109a44(self->layout, DAT_00393dd8, 0);
    FUN_00108e6c(self->layout, 2900.0f);
    FUN_001090f4(self->layout, -256);
    void *b = FUN_00000bcc(0x210);
    if (b != 0)
        b = FUN_0022cd38(b);
    self->board = (Board *)b;
    if (!(self->board)) { FUN_001eb3b8(DAT_003938fc, DAT_00393e04, DAT_00393934, 1947); for (;;) {} }
    self->board->f170 = FUN_001fc5c8()->f1368;
    FUN_0022d848(self->board, 1);
    FUN_0001c73c(DAT_003b7ebc);
    FUN_00225e94(self->panes, self->layout, DAT_00393b54, 3);
    FUN_00225f18(self->items, self->panes, DAT_002d85d8, 16);
    FUN_00225fb4(self->item1, self->panes, DAT_002d87e8, 1);
    FUN_00226050(self->item3, self->panes, DAT_002d880c, 3);
    bool shown;
    int i;
    int n;
    void *res;
    Prize *p;
    p = FUN_001fc5c8()->prizes;
    shown = false;
    for (i = 0; i < 10; i++, p++) {
        if (p->kind == 5) {
            n = p->id;
            if (n == 0)
                n = 1;
            FUN_0001c5f4(DAT_003b7ebc, DAT_00393e10, n);
            res = FUN_00000bcc(16);
            if (res != 0)
                res = FUN_00065884(res);
            FUN_00065ab8(res, DAT_00393e40, 1, DAT_00393c30);
            void *node = FUN_00014d64(FUN_000661a8(res, 1, 0), DAT_00393e74);
            char buf[8];
            FUN_000143b0(buf, DAT_00393e78, n);
            FUN_000111c0(node, buf, 2);
            void *pane = FUN_00000bcc(0x54);
            if (pane != 0)
                pane = FUN_0010873c(pane);
            self->prize_panes[p->id] = pane;
            FUN_00109b08(self->prize_panes[p->id], res, DAT_00393e80, 0);
            FUN_00108e6c(self->prize_panes[p->id], 2900.0f);
            FUN_001090f4(self->prize_panes[p->id], -256);
            if (!shown)
                FUN_00226820(self->anim1bc0, self->prize_panes[p->id]);
            shown = true;
            FUN_0001c73c(DAT_003b7ebc);
        }
    }
    FUN_002267ac(self->anim1b34, self->panes[1]);
    FUN_002267ac(self->anim1c4c, self->panes[0]);
    FUN_00226820(self->anim1cd8, self->board);
}
