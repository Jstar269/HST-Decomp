/* HSTMATCH module=hstp_trans_main.prx start=0x0018e8a4 end=0x0018eb74 symbol=FUN_0018e8a4 lang=c++ */
/* Reconstruction by an AI agent: port of wait_page_show_001821b0.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the second parameter is the id of a character (it picks a name from text group 12) and has the enum type of the characters; exact match verified; MATCH-PENDING matching idiom: the parameter is copied into the local `id`, which only gives it a register of its own; names and types await human review. */
/* Switches the lobby scene to its wait page: hides the old widgets, writes the name of the character and shows the five player marks. */
enum { MARKS = 5, FIRST_MARK = 53, NO_PLAYER = 0x7fffffff, NAME_TEXTS = 12 };

#include "hst/mt_chara.h"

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
void FUN_00105470(Picture *, int hidden);
void FUN_00108e6c(void *, float);
void FUN_00108f54(void *, int);
void FUN_001090f4(void *, int);
void FUN_00113a50(Note *);
Room *FUN_00177e98(void);
void FUN_0018da94(Screen *);
void FUN_00192ac4(Screen *, int);
const char *FUN_0020d1e0(int, int, int);
}

extern "C" void FUN_0018e8a4(Screen *self, MtChara chara)
{
    int id = chara;
    if (self->panel) {
        FUN_00108e6c(self->panel, 100000.0f);
        FUN_001090f4(self->panel, -1);
    }
    FUN_00108f54(self->frame, 1);
    if (self->layout) {
        FUN_00108f54(self->layout, 0);
        FUN_00108f54(self->names, 0);
    }
    self->unk0c = false;
    self->unk0d = false;
    self->waiting = true;
    self->w1f4c->SetVisible(0);
    self->w1f5c->SetVisible(1);
    self->w1f60->SetVisible(0);
    self->w1f70->SetVisible(0);
    Note *note = self->note;
    note->text = FUN_0020d1e0(NAME_TEXTS, 0, chara);
    note->cursor = 0;
    FUN_00113a50(note);
    for (int i = 0; i < MARKS; i++) {
        int player = FUN_00177e98()->seats[i];
        Mark &mark = self->items[FIRST_MARK + i];
        if (player == NO_PLAYER) {
            FUN_00105470(mark.picture, 1);
        } else {
            FUN_00105470(mark.picture, 0);
            if (player == 2) {
                if (FUN_00177e98()->players == MARKS)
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
    switch (FUN_00177e98()->kind) {
    case 1: self->kindMark[0]->SetVisible(0); break;
    case 2: self->kindMark[1]->SetVisible(0); break;
    case 3: self->kindMark[2]->SetVisible(0); break;
    }
    FUN_00192ac4(self, id);
    FUN_0018da94(self);
}
