/* HSTMATCH module=EBOOT.BIN start=0x001821b0 end=0x00182480 symbol=FUN_001821b0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); near miss, see the end; names and types await human review. */
/* Switches the lobby scene to its wait page: hides the old widgets, writes the note text and shows the five player marks. */
enum { MARKS = 5, FIRST_MARK = 53, NO_PLAYER = 0x7fffffff, NOTE_TEXT = 12 };

class Widget {
public:
    virtual void func0();
    virtual void SetVisible(int visible);
};
struct Picture {
    char pad00[0x24];
    int cell;                   /* 0x24 */
    int firstCell;              /* 0x28 */
    void SetCell(int n) { cell = n; firstCell = n; }
};
struct Mark {
    Picture *picture;           /* 0x00 */
    int cell;                   /* 0x04 */
    char pad08[0x14 - 8];
};
struct Note {
    char pad000[0xf8];
    const char *text;           /* 0x0f8 */
    char pad0fc[0x138 - 0xfc];
    int cursor;                 /* 0x138 */
};
struct Seats {
    int *data;
    unsigned size;
    unsigned capacity;
    int &operator[](unsigned i) { return data[i]; }
};
struct Room {
    char pad000[0x584];
    int kind;                   /* 0x584 */
    char pad588[0x5bc - 0x588];
    int players;                /* 0x5bc */
    Seats seats;                /* 0x5c0 */
};
struct Screen {
    char pad0000[4];
    void *panel;                /* 0x0004 */
    char pad0008[4];
    bool unk0c;                 /* 0x000c */
    bool unk0d;                 /* 0x000d */
    char pad000e[2];
    void *frame;                /* 0x0010 */
    char pad0014[0x1f45 - 0x14];
    bool waiting;               /* 0x1f45 */
    char pad1f46[2];
    void *layout;               /* 0x1f48 */
    Widget *w1f4c;              /* 0x1f4c */
    char pad1f50[0x1f5c - 0x1f50];
    Widget *w1f5c;              /* 0x1f5c */
    Widget *w1f60;              /* 0x1f60 */
    Widget *kindMark[3];        /* 0x1f64 */
    Widget *w1f70;              /* 0x1f70 */
    Mark items[64];             /* 0x1f74 */
    char pad2474[0x2864 - 0x2474];
    void *names;                /* 0x2864 */
    char pad2868[0x2870 - 0x2868];
    Note *note;                 /* 0x2870 */
};

extern "C" {
void FUN_000ffb3c(Picture *, int hidden);
void FUN_00103540(void *, float);
void FUN_00103628(void *, int);
void FUN_001037c8(void *, int);
void FUN_0010d4a8(Note *);
Room *FUN_0016bc70(void);
void FUN_001813a0(Screen *);
void FUN_00186378(Screen *, int);
const char *FUN_001fea10(int, int, int);
}

struct Key {
    int n;
    operator int() const { return n; }
};

extern "C" void FUN_001821b0(Screen *self, Key language)
{
    if (self->panel) {
        FUN_00103540(self->panel, 100000.0f);
        FUN_001037c8(self->panel, -1);
    }
    FUN_00103628(self->frame, 1);
    if (self->layout) {
        FUN_00103628(self->layout, 0);
        FUN_00103628(self->names, 0);
    }
    self->unk0c = false;
    self->unk0d = false;
    self->waiting = true;
    self->w1f4c->SetVisible(0);
    self->w1f5c->SetVisible(1);
    self->w1f60->SetVisible(0);
    self->w1f70->SetVisible(0);
    Note *note = self->note;
    note->text = FUN_001fea10(NOTE_TEXT, 0, language);
    note->cursor = 0;
    FUN_0010d4a8(note);
    for (int i = 0; i < MARKS; i++) {
        int player = FUN_0016bc70()->seats[i];
        Mark &mark = self->items[FIRST_MARK + i];
        if (player == NO_PLAYER) {
            FUN_000ffb3c(mark.picture, 1);
        } else {
            FUN_000ffb3c(mark.picture, 0);
            if (player == 2) {
                if (FUN_0016bc70()->players == MARKS)
                    mark.picture->SetCell(mark.cell + i);
                else
                    mark.picture->SetCell(mark.cell + 4);
            } else if (player == 4) {
                mark.picture->SetCell(mark.cell + 5);
            } else {
                mark.picture->SetCell(mark.cell + i);
            }
        }
    }
    self->kindMark[0]->SetVisible(1);
    self->kindMark[1]->SetVisible(1);
    self->kindMark[2]->SetVisible(1);
    switch (FUN_0016bc70()->kind) {
    case 1: self->kindMark[0]->SetVisible(0); break;
    case 2: self->kindMark[1]->SetVisible(0); break;
    case 3: self->kindMark[2]->SetVisible(0); break;
    }
    FUN_00186378(self, language);
    FUN_001813a0(self);
}
// NEAR 2 of 180 words (2 aligned, length 180) (lane lib, 2026-12-25): only the frame size (retail 32, ours 48). Retail puts the parameter language below the loop index and offset (s2 under s4, s3); a plain int parameter takes s4 instead (14 words). A struct parameter gives the right registers but adds a stack slot. The marks are items 53 to 57 of the table at 0x1f74, as in item_tab_switch_00185970.cpp.
