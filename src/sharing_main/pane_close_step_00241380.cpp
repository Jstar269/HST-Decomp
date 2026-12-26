/* HSTMATCH module=hstp_trans_main.prx start=0x00241380 end=0x00241490 symbol=FUN_00241380 lang=c++ rodata=0x002da204 */
/* Hand-written reconstruction (lane p6, Claude Sonnet 5.6) from the disassembly, starting from wip/pane_close_step_00231280.cpp of lanes big3 and big; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the first test is a switch with the STATE_WAIT case listed before STATE_DONE (an if lets the compiler reuse its constant 1 as the result of CanSwitch). */

struct Settings {
    char pad00[0x8b];
    signed char unk8b_0 : 4;
    signed char unk8b_4 : 2;
};

enum State { STATE_WAIT, STATE_DONE };

struct Pane {
    virtual void v0();
    virtual void Accept();
    virtual void Refuse();
    char pad004[0x54 - 4];
    unsigned char changed;      /* 0x054 */
    char pad055[0x414 - 0x55];
    int mode;                   /* 0x414 */
};

/* One step of a pane that closes. */
struct PaneStep {
    Pane *pane;
    State state;                /* 0x04 */

    /* Store the state; going back to waiting tells the pane. */
    void SetState(State next)
    {
        state = next;
        switch (state) {
        case STATE_WAIT:
            pane->Accept();
            break;
        }
    }
};

extern "C" {
extern Settings *DAT_003751d4;
extern char DAT_003eaad8[];
bool FUN_0023e74c(Pane *);
void FUN_002400e4(Pane *);
void FUN_001bfc3c(char *, int);
}

static inline bool CanSwitch(const Pane *pane)
{
    switch (pane->mode) {
    case 0:
    case 3:
    case 4:
        return true;
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
        return false;
    }
    return true;
}

/* While nothing else is held, apply the choices of a pane that may switch and mark it done; otherwise refuse. */
extern "C" void FUN_00241380(PaneStep *self)
{
    switch (self->state) {
    case STATE_WAIT:
        break;
    case STATE_DONE:
        return;
    }
    if (DAT_003751d4->unk8b_4 == 0 && CanSwitch(self->pane) && self->state == STATE_WAIT) {
        FUN_0023e74c(self->pane);
        FUN_002400e4(self->pane);
        if (self->pane->changed)
            FUN_001bfc3c(DAT_003eaad8, 4);
        self->SetState(STATE_DONE);
        return;
    }
    self->pane->Refuse();
}
