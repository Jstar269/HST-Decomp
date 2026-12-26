/* HSTMATCH module=hstp_trans_main.prx start=0x002b2e38 end=0x002b3668 symbol=FUN_002b2e38 lang=c++ */
/* Reconstruction by an AI agent: port of message_window_update_002a3720.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

struct Node {
    char pad00[0x78];
    float alpha;           /* 0x78 */
};

struct Arrow {
    virtual void m0();
    virtual void SetHidden(int hidden);
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void Restart();
};

/* Prints the text letter by letter. */
struct Printer {
    const char *source;    /* 0x000 */
    char text[0x100];      /* 0x004 */
    int length;            /* 0x104 */
    int rest;              /* 0x108 frames since the last letter */
    u8 confirmed;          /* 0x10c */
};

enum { LAST_REST_FRAME = 3, SHOW_FRAMES = 30 };

enum WindowState { STATE_OFF, STATE_PRINT, STATE_WAIT, STATE_SHOW, STATE_FADE };

struct MessageWindow {
    void *vtable;          /* 0x00 */
    Node **nodes;       /* 0x04 */
    char pad08[0x54 - 8];
    int state;             /* 0x54 */
    int frame;             /* 0x58 */
    Node *text;            /* 0x5c */
    int unk60;             /* 0x60 */
    Arrow *arrow;          /* 0x64 */
    char pad68[0x70 - 0x68];
    u8 closesItself;       /* 0x70 */
    char pad71[3];
    Printer printer;       /* 0x74 */
};

struct Pad {
    char pad00[0x8b];
    signed char unk8b0 : 2;
    signed char confirm : 2;
};

extern "C" {
extern Pad *DAT_003751d4;
extern float DAT_003a9688;              /* step of the alpha, 0.15 */
extern float DAT_003a968c, DAT_003a9690; /* 0 and 1 */
extern float DAT_003a9694, DAT_003a9698; /* 0 and 1 */
char *FUN_000149a8(char *, const char *); /* strcpy */
void FUN_00108a2c(MessageWindow *);
void FUN_00108dac(MessageWindow *);
void FUN_00108f54(MessageWindow *, int hidden);
void FUN_002699bc(Node *, const char *, int, int);
const char *FUN_002b3668(Printer *);
void FUN_002b3670(Printer *);
}

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline void AddAlpha(MessageWindow *self, float step)
{
    float &alpha = self->nodes[0]->alpha;
    alpha = Clamp(step + alpha, DAT_003a968c, DAT_003a9690);
    self->text->alpha = Clamp(self->text->alpha + step, DAT_003a9694, DAT_003a9698);
    FUN_00108dac(self);
}

static inline int IsConfirmed(void)
{
    return (DAT_003751d4->confirm != 0) ^ 1;
}

static inline void SetState(MessageWindow *self, int state)
{
    self->state = state;
    self->frame = 0;
    switch (self->state) {
    case STATE_OFF:
        self->nodes[0]->alpha = 0.0f;
        self->text->alpha = 0.0f;
        FUN_00108dac(self);
        FUN_00108f54(self, 1);
        break;
    case STATE_PRINT:
        FUN_00108f54(self, 0);
        break;
    case STATE_WAIT:
        self->arrow->SetHidden(0);
        self->arrow->Restart();
        break;
    case STATE_SHOW:
        self->arrow->SetHidden(1);
        break;
    case STATE_FADE:
        break;
    }
}

static inline void Print(MessageWindow *self)
{
    FUN_00108a2c(self);
    FUN_002b3670(&self->printer);
    FUN_002699bc(self->text, FUN_002b3668(&self->printer), 0, 1);
}

/* Runs the message window for one frame: fades in while the text is printed, waits for the button or for the time, fades
   out. */
extern "C" void FUN_002b2e38(MessageWindow *self)
{
    switch (self->state) {
    case STATE_OFF:
        break;
    case STATE_PRINT:
        self->arrow->SetHidden(1);
        AddAlpha(self, DAT_003a9688);
        Print(self);
        if (self->printer.rest > LAST_REST_FRAME) {
            if (self->closesItself)
                SetState(self, STATE_SHOW);
            else
                SetState(self, STATE_WAIT);
        } else if (IsConfirmed()) {
            FUN_000149a8(self->printer.text, self->printer.source);
            self->printer.rest = 0x7fffffff;
            AddAlpha(self, 1.0f);
        }
        break;
    case STATE_WAIT:
        self->arrow->SetHidden(0);
        Print(self);
        if (self->printer.confirmed)
            SetState(self, STATE_FADE);
        break;
    case STATE_SHOW:
        self->arrow->SetHidden(1);
        Print(self);
        if (self->frame >= SHOW_FRAMES)
            SetState(self, STATE_FADE);
        break;
    case STATE_FADE:
        AddAlpha(self, -DAT_003a9688);
        if (self->nodes[0]->alpha <= 0.0f)
            SetState(self, STATE_OFF);
        break;
    }
    self->frame++;
}
