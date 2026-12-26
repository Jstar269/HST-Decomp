/* HSTMATCH module=hstp_trans_main.prx start=0x002664fc end=0x00266664 symbol=FUN_002664fc lang=c++ */
/* Reconstruction by an AI agent: port of player_state_text_0025604c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

extern const char DAT_003a6240[];   /* "%d " */
extern const char DAT_003a6244[];   /* "%d" */

struct VC {
    virtual void d0();
    virtual void m1(int);
};

struct Widget : VC {
    char pad[0xf8 - 4];
    const char *text;
    char pad2[0x138 - 0xfc];
    int flag;
};

struct SubEntry {           /* a drawn entry that moves with the score */
    char pad[4];
    short y;
    short pad2;
    short y2;
};

struct Player {
    char pad[0x90];
    SubEntry *sub;
    char pad2[0xa4 - 0x94];
};

struct Obj {
    Player players[4];
    char pad_290[0x29c - 0x290];
    int state[4];
    char pad_2ac[0x390 - (0x29c + 16)];
    Widget *widgets[4];
    char pad_3a0[0x3c0 - (0x390 + 16)];
    int scores[4];
};

extern "C" {
void FUN_000143b0(char *, const char *, ...);
void FUN_00113a50(Widget *);
}

struct TextSlot { char text[8]; };
extern TextSlot DAT_003f3ad0[];

/* Text buffer of a player's score. */
inline char *TextAt(int index)
{
    return DAT_003f3ad0[index].text;
}
inline const char *TextForWidget(const TextSlot *slots, int index)
{
    return slots[index].text;
}

inline void MoveTo(SubEntry *sub, short to)
{
    short delta = to - sub->y;
    sub->y = to;
    sub->y2 += delta;
}

inline void SetText(Widget *w, const char *text)
{
    w->text = text;
    w->flag = 1;
    FUN_00113a50(w);
}

/* Sets the state of a player and shows it in the player's widget. */
extern "C" void FUN_002664fc(Obj *self, int idx, int val)
{
    self->state[idx] = val;
    if (self->players[idx].sub != 0)
        MoveTo(self->players[idx].sub, self->scores[idx]);
    if (self->widgets[idx] == 0)
        return;
    if (self->state[idx] == 9) {
        self->widgets[idx]->m1(1);
        return;
    }
    if (val < 10)
        FUN_000143b0(TextAt(idx), DAT_003a6240, val);
    else
        FUN_000143b0(TextAt(idx), DAT_003a6244, val);
    SetText(self->widgets[idx], TextForWidget(DAT_003f3ad0, idx));
    if (self->players[idx].sub != 0)
        MoveTo(self->players[idx].sub, self->scores[idx] + 8);
}
