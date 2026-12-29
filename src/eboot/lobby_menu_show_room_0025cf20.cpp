/* HSTMATCH module=EBOOT.BIN start=0x0025cf20 end=0x0025d580 symbol=FUN_0025cf20 lang=c++ helpers=FUN_0013b394@0x0013b394-0x0013b868 */
/* Reconstruction by an AI agent from the disassembly (field names after include/hst/adhoc_menu.h, counter digits after titleinfo_menu_update_0028e750.cpp); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x0013b394 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
#include "hst/text_bank_lookup.h"
#include "hst/ground_dim.h"

extern "C" void FUN_0013b394(DimGround *self)
{
    DimStep(self);
}


#pragma inline_depth(8)

enum { TEXT_BANK_RULES = 14, RANGERS = 4, MEMBERS = 4, LINES = 3 };

/* Sprite of the layout. */
struct Item {
    char pad00[4];
    short x0;                           /* 0x04 */
    short pad06;
    short x1;                           /* 0x08 */
    char pad0a[0x24 - 0xa];
    int frame;                          /* 0x24 */
    int first;                          /* 0x28 */
    void SetAll(int n) { frame = n; first = n; }
    void SetFrame(int n) { frame = first + n; }
    void SetX(short x)
    {
        short d = x - x0;
        x0 = x;
        x1 += d;
    }
};
struct Group {
    virtual void m0();
    virtual void Hide(bool);
};
struct Label : Group {
    char pad04[0xf8 - 4];
    const char *text;                   /* 0xf8 */
    char padfc[0x138 - 0xfc];
    int align;                          /* 0x138 */
};
struct Rules { int kind; int sudden; int unk08; int unk0c; int unk10; int unk14; int unk18; };
struct Entry {
    char chara[0xc8];
    unsigned char computer;             /* 0xc8 */
    char name[0xec - 0xc9];             /* 0xc9 */
    float regulation;                   /* 0xec */
    unsigned char rank;                 /* 0xf0 */
    char padf1[3];
};
struct Room {
    char pad000[0x18];
    char title[0x58 - 0x18];            /* 0x018 */
    int kind;                           /* 0x058 */
    int unk5c;                          /* 0x05c */
    int court;                          /* 0x060 */
    char pad064[0x70 - 0x64];
    int options;                        /* 0x070 */
    char pad074[0x80 - 0x74];
    int teams;                          /* 0x080 */
    char pad084[0x8c - 0x84];
    int Players() const { return players; }
    int Kind() const { return kind; }
    int Sudden() const { return unk5c; }
    int players;                        /* 0x08c */
    char pad090[4];
    Entry entries[MEMBERS];             /* 0x094 */
    const char *Name(int i) const { return entries[i].name; }
    char pad464[0x4e0 - 0x464];
    int comment;                        /* 0x4e0 */
    char pad4e4[0x2c08 - 0x4e4];
    int selected;                       /* 0x2c08 */
    int count;                          /* 0x2c0c */
};
struct Bounce { int v[4]; };
struct Menu {
    char pad000[0x5c];
    Room *room;                         /* 0x05c */
    char pad060[0x70 - 0x60];
    Group *grpItems;                    /* 0x070 */
    Group *grpMembers;                  /* 0x074 */
    char pad078[4];
    Label *title;                       /* 0x07c */
    Label *comment;                     /* 0x080 */
    int page;                           /* 0x084 */
    char courts[0x114 - 0x88];          /* 0x088 */
    Item *sankaNum;                     /* 0x114 */
    int sankaNumValue;
    Item *shiaiType;                    /* 0x11c */
    int shiaiTypeValue;
    Item *sdType;                       /* 0x124 */
    int sdTypeValue;
    Item *shiaiBg;                      /* 0x12c */
    int shiaiBgValue;
    Item *ranger[RANGERS];              /* 0x134 */
    short rangerX[RANGERS];             /* 0x144 */
    int rangerBase;                     /* 0x14c */
    Label *courtName;                   /* 0x150 */
    Item *yajirushiL;                   /* 0x154 */
    Item *yajirushiR;                   /* 0x158 */
    Bounce arrowL;                      /* 0x15c */
    Bounce arrowR;                      /* 0x16c */
    Label *koumoku[LINES];              /* 0x17c */
    char pad188[4];
    int options;                        /* 0x18c */
    char pad190[0x1f8 - 0x190];
    Label *memberName[MEMBERS];         /* 0x1f8 */
    Item *rank[MEMBERS];                /* 0x208 */
    int rankValue;                      /* 0x218 */
    Label *regulation[MEMBERS];         /* 0x21c */
    char regulationText[MEMBERS][64];   /* 0x22c */
    char pad32c[0x38c - 0x32c];
    Item *tens;                         /* 0x38c */
    Item *ones;
    Item *totalTens;
    Item *totalOnes;
    short digitX[4];                    /* 0x39c */
    Item *nodate[MEMBERS][2];           /* 0x3a4 */
};

extern "C" {
extern const int DAT_002ca6f8[][RANGERS]; /* ranger picture of each seat for the team patterns */
extern char DAT_002ca7ec[];             /* "(%5.2f)" */
extern int DAT_002fdab8;
unsigned FUN_00014a40(const char *);    /* strlen */
void FUN_000143b0(char *, const char *, ...);
void FUN_000ffb3c(Item *, bool);
void FUN_0010d4a8(Label *);
TextBank *FUN_0018c9f4(int);
void FUN_002534b4(void *, int);
int FUN_002535f0(void *, int);
void FUN_002536f0(int *);
void FUN_0027fef0(Bounce *, float);
const char *FUN_0028007c(int *);
const char *FUN_00280088(int *);
const char *FUN_00280094(int *);
const char *FUN_002800a0(int *);
}

static inline void SetText(Label *label, const char *text)
{
    label->text = text;
    label->align = 1;
    FUN_0010d4a8(label);
}
static inline int Clamp(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

/* Fills the widgets of the lobby menu with the selected room: rules, court, members and the room counter. */
extern "C" void FUN_0025cf20(Menu *self)
{
    Room *room = self->room;
    self->sankaNum->SetAll(self->sankaNumValue + room->Players());
    self->shiaiType->SetAll(self->shiaiTypeValue + room->Kind());
    self->sdType->SetAll(self->sdTypeValue + room->Sudden());
    self->shiaiBg->SetAll(self->shiaiBgValue + room->Sudden());
    if (room->unk5c == 0) {
        FUN_000ffb3c(self->ranger[0], true);
        FUN_000ffb3c(self->ranger[1], false);
        FUN_000ffb3c(self->ranger[2], false);
        FUN_000ffb3c(self->ranger[3], true);
        self->ranger[1]->SetX((self->rangerX[0] + self->rangerX[1]) / 2);
        self->ranger[2]->SetX((self->rangerX[2] + self->rangerX[3]) / 2);
        self->ranger[1]->SetAll(self->rangerBase);
        self->ranger[2]->SetAll(self->rangerBase + 1);
    } else {
        for (unsigned i = 0; i < RANGERS; i++) {
            FUN_000ffb3c(self->ranger[i], false);
            self->ranger[i]->SetX(self->rangerX[i]);
            self->ranger[i]->SetAll(self->rangerBase + DAT_002ca6f8[room->teams][i]);
        }
    }
    SetText(self->title, room->title);
    int comment = self->room->comment;
    SetText(self->comment, TextGet(FUN_0018c9f4(TEXT_BANK_RULES), 0, comment));
    SetText(self->courtName, FUN_0028007c(&room->kind));
    FUN_000ffb3c(self->yajirushiL, self->room->selected == 0);
    int count = self->room->count;
    bool last = true;
    if (count != 0 && self->room->selected != count - 1)
        last = false;
    FUN_000ffb3c(self->yajirushiR, last);
    FUN_0027fef0(&self->arrowL, 0.5f);
    FUN_0027fef0(&self->arrowR, 0.5f);
    FUN_002534b4(self->courts, FUN_002535f0(self->courts, room->court));
    self->grpItems->Hide(self->page != 0);
    self->grpMembers->Hide(self->page != 1);
    SetText(self->koumoku[0], FUN_00280088(&room->kind));
    SetText(self->koumoku[1], FUN_00280094(&room->kind));
    SetText(self->koumoku[2], FUN_002800a0(&room->kind));
    self->options = room->options;
    FUN_002536f0(&self->options);
    for (int i = 0; i < MEMBERS; i++) {
        const char *name = room->Name(i);
        int length = FUN_00014a40(name);
        SetText(self->memberName[i], name);
        FUN_000ffb3c(self->nodate[i][0], length != 0 || self->page == 0);
        if (room->entries[i].computer) {
            FUN_000ffb3c(self->rank[i], true);
            self->regulation[i]->Hide(true);
            FUN_000ffb3c(self->nodate[i][1], false);
        } else {
            FUN_000ffb3c(self->rank[i], length == 0 || self->page == 0);
            self->rank[i]->SetAll(self->rankValue + room->entries[i].rank);
            FUN_000143b0(self->regulationText[i], DAT_002ca7ec, room->entries[i].regulation);
            self->regulation[i]->Hide(length == 0 || self->page == 0);
            SetText(self->regulation[i], self->regulationText[i]);
            FUN_000ffb3c(self->nodate[i][1], length != 0);
        }
    }
    int number = self->room->selected + 1;
    int total = self->room->count;
    int n = Clamp(number, DAT_002fdab8, total);
    self->tens->SetFrame(n / 10);
    FUN_000ffb3c(self->tens, n / 10 == 0);
    self->ones->SetFrame(n % 10);
    self->totalTens->SetFrame(total / 10);
    FUN_000ffb3c(self->totalTens, total / 10 == 0);
    self->totalOnes->SetFrame(total % 10);
}
