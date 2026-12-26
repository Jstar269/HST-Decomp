/* HSTMATCH module=EBOOT.BIN start=0x0025604c end=0x002561b4 symbol=FUN_0025604c lang=c++ */
/* Reconstruction by an AI agent from the disassembly, sibling of slot_text_pair_00255ec8.cpp; exact match verified; names and types await human review. */

extern const char DAT_002fd698[];   /* "%d " */
extern const char DAT_002fd69c[];   /* "%d" */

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
void FUN_0010d4a8(Widget *);
}

struct TextSlot { char text[8]; };
extern TextSlot DAT_0034a7a0[];

/* Text buffer of a player's score. */
inline char *TextAt(int index)
{
    return DAT_0034a7a0[index].text;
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
    FUN_0010d4a8(w);
}

/* Sets the state of a player and shows it in the player's widget. */
extern "C" void FUN_0025604c(Obj *self, int idx, int val)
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
        FUN_000143b0(TextAt(idx), DAT_002fd698, val);
    else
        FUN_000143b0(TextAt(idx), DAT_002fd69c, val);
    SetText(self->widgets[idx], TextForWidget(DAT_0034a7a0, idx));
    if (self->players[idx].sub != 0)
        MoveTo(self->players[idx].sub, self->scores[idx] + 8);
}
