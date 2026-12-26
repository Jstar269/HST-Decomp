/* HSTMATCH module=hstp_trans_main.prx start=0x00097110 end=0x0009733c symbol=FUN_00097110 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" void FUN_0009733c(const char *, ...);
extern "C" const char DAT_00378dec[], DAT_00378e18[], DAT_00378e3c[];
extern "C" const int DAT_002ceb3c[];
extern "C" void FUN_00097368(int, int, char *, char *, unsigned char);
extern "C" void FUN_000545c4(void *, char *, int *, int);
struct Dialog_00097110 {
    virtual void v0();
    virtual void v1();
    virtual bool Open(char *body, char *title, int a, int b, int c, int d);
    virtual void Close();
    char pad_04[0x8c - 4];
    void *window;
    char pad_90[0x1b0 - 0x90];
    int kind;
    int value;
    short choice;
    unsigned char alt;
};
static inline bool IsPlain_00097110(int kind) { bool r = true; if (kind != 0 && kind != 5) r = false; return r; }
extern "C" bool FUN_00097110(Dialog_00097110 *self, int kind, int value, short choice, bool alt)
{
    bool result = false;
    if (!(kind >= 0 && kind < 6)) {
        FUN_0009733c(DAT_00378dec, DAT_00378e18, DAT_00378e3c, 59);
        for (;;) {}
    }
    self->Close();
    self->kind = 6;
    self->value = -1;
    self->choice = 0;
    self->alt = 0;
    self->kind = kind;
    self->value = value;
    self->choice = choice;
    self->alt = IsPlain_00097110(self->kind) ? false : alt;
    if (self->value >= 0) {
        char body[64];
        char title[64];
        FUN_00097368(self->kind, self->value, body, title, self->alt);
        result = self->Open(body, title, 0, 0, 0, 1);
        if (!result && self->alt && self->kind != 2) {
            self->alt = 0;
            FUN_00097368(self->kind, self->value, body, title, self->alt);
            result = self->Open(body, title, 0, 0, 0, 1);
        }
        if (result && (unsigned)(self->kind - 1) < 2 && self->choice) {
            int labels[2] = { 0 };
            labels[0] = DAT_002ceb3c[0];
            labels[1] = DAT_002ceb3c[self->choice];
            FUN_000545c4(self->window, title, labels, 1);
        }
    }
    return result;
}
