/* HSTMATCH module=hstp_trans_main.prx start=0x0026a188 end=0x0026a46c symbol=FUN_0026a188 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/cleanup_and_reset_flags_00259cd8.cpp); exact match verified; names and types await human review. */
/* Deactivate a versus screen: switch its models off, note which players still need a new match, then reset the view. */
struct Model {
    virtual void s0();
    virtual void s1();
    virtual void SetState(int state);
    virtual void s3();
    virtual void s4();
    virtual void SetPriority(int priority);
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void SetVisible(int visible);
};

struct Panel;

struct Node {
    char pad00[0xe];
    unsigned short flags;     /* 0x0e */
};

struct PlayerView {
    Panel *panels[5];         /* 0x000 */
    int unk014;               /* 0x014 */
    Panel *unk018;            /* 0x018 */
    Panel *unk01c;            /* 0x01c */
    int unk020;               /* 0x020 */
    Node *unk024;             /* 0x024 */
    char pad028[0xa4 - 0x28];
};


struct Match {
    char pad0000[0x1ba8];
    struct Entry {
        unsigned char done;             /* 0x1ba8 */
        char pad001[0x24];
        unsigned char online;           /* 0x1bcd */
        char pad026[0x458 - 0x26];
    } entries[4];
};

class Screen {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual bool IsActive();
    char pad004[0x58 - 4];
    Model *back;              /* 0x058 */
    char pad05c[0x60 - 0x5c];
    int slots[4];             /* 0x060 */
    char pad070[0x270 - 0x70];
    PlayerView views[4];      /* 0x270 */
    char pad500[0x54c - 0x500];
    bool waiting[4];          /* 0x54c */
    Model *unk550[4];         /* 0x550 */
    Model *unk560[4];         /* 0x560 */
    Panel *unk570[4];         /* 0x570 */
    char pad580[0x640 - 0x580];
    Match *match;             /* 0x640 */
    bool twoPlayers;          /* 0x644 */
    char pad645[0x658 - 0x645];
    Model *title;             /* 0x658 */
    char pad65c[0x684 - 0x65c];
    Model *dialog;            /* 0x684 */
    int PlayerCount() const { return twoPlayers ? 2 : 4; }
};

extern "C" {
void FUN_00105570(Panel *, int);
void FUN_00108aec(Screen *);
void FUN_00264b2c(int *);
void FUN_00108cec(Screen *, int, float);
void FUN_00108da0(Screen *);
}

static inline void Hide(Model *m) { if (m) m->SetPriority(-1); }
static inline void Hide(Panel *p) { if (p) FUN_00105570(p, -1); }

extern "C" void FUN_0026a188(Screen *self)
{
    Hide(self->back);
    Hide(self->title);
    for (int i = 0; i < self->PlayerCount(); i++) {
        Hide(self->views[i].unk018);
        Hide(self->views[i].unk01c);
        Hide(self->unk550[i]);
        Hide(self->unk560[i]);
        Hide(self->unk570[i]);
        Hide(self->views[i].panels[0]);
        Hide(self->views[i].panels[1]);
        Hide(self->views[i].panels[2]);
        Hide(self->views[i].panels[3]);
        Hide(self->views[i].panels[4]);
        bool done = self->match->entries[i].done;
        unsigned char online = self->match->entries[i].online;
        self->waiting[i] = done || !online;
        self->waiting[i] = done || !online;
    }
    if (self->dialog) {
        self->dialog->SetState(1);
        if (self->IsActive())
            FUN_00108aec(self);
        self->dialog->SetState(0);
        if (self->IsActive())
            FUN_00264b2c(self->slots);
        FUN_00108cec(self, 0, 100000.0f);
        self->dialog->SetPriority(-1);
        self->dialog->SetVisible(1);
        FUN_00108da0(self);
    } else {
        if (self->IsActive())
            FUN_00108aec(self);
        if (self->IsActive() && (self->views[0].unk024->flags & 3) == 0)
            FUN_00264b2c(self->slots);
    }
}
