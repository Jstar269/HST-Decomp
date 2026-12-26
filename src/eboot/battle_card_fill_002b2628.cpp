/* HSTMATCH module=EBOOT.BIN start=0x002b2628 end=0x002b2d78 symbol=FUN_002b2628 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (from the near miss of lane big-20261224); exact match verified; names and types await human review. */
#include "hst/battle_cards.h"

extern "C" {
extern const char DAT_00302e90[];       /* "card%02d" */
extern const char DAT_00302e9c[];       /* "c%d_winicon0" */
extern const char DAT_00302fd0[];       /* "c%d_keishiki_info0" */
extern const char DAT_00302fe4[];       /* "c%d_npc0" */
extern const char DAT_00302ff0[];       /* "c%d_npc_name0" */
extern const char DAT_00303000[];       /* "c%d_npc_name1" */
extern const char DAT_00303010[];       /* "c%d_dani0" */
extern const char DAT_0030301c[];       /* "c%d_dani1" */
extern const char DAT_00303028[];       /* "c%d_result_icon0" */
extern const char DAT_0030303c[];       /* "c%d_result_num0" */
extern const ResultIcons DAT_0030304c;
extern const char DAT_00303064[];       /* "c%d_nosele0" */
extern const char DAT_00303070[];       /* "c%d_nosele1" */
extern const char DAT_0030307c[];       /* "c%d_no_npc0" */
extern const char DAT_00303088[];       /* "" */
void FUN_000143b0(char *, const char *, ...);
void FUN_000ffb3c(Sprite *, bool);
Sprite *FUN_001026b8(CardPart *, const char *name);
CardPart *FUN_001039d8(void *panes, const char *name, int nth);
void FUN_0010d4a8(CardPart *);
void FUN_0010f5d4(CardPart *, int);
unsigned FUN_00218bf4(void);
void FUN_002b23d8(CardScreen *, const char *pane, int index);
}

static inline bool Eq(int a, int b) { return a == b; }

static inline Sprite *CardSprite(CardScreen *self, const char *pane, const char *name)
{
    return FUN_001026b8(FUN_001039d8(self->panes, pane, 0), name);
}

static inline void SetText(CardPart *part, const char *text)
{
    part->text = text;
    part->align = 0;
    FUN_0010d4a8(part);
}

/* Shows sheet n of a portrait and hides the others. */
static inline void ShowOnly(CardPart *p, const int &n)
{
    for (int i = 0; i < p->count; i++)
        FUN_000ffb3c(p->Sheet(i), i != n);
}

/* A portrait is a tile of one of its sheets of 64. */
static inline void ShowFace(Sprite *s, const CardRec *card)
{
    CardPart *p = s->part;
    int n = card->face / 64;
    p->SetTile(n, card->face % 64);
    ShowOnly(p, n);
}

/* Fills card `index` of the screen from record `row` of a page. */
extern "C" void FUN_002b2628(CardScreen *self, int page, int row, int index)
{
    CardRec *card = &self->pages[page].data[row];
    char pane[8];
    char name[64];
    FUN_000143b0(pane, DAT_00302e90, index);
    FUN_001039d8(self->panes, pane, 0)->Show(0);
    bool fresh = Eq(card->result, 0);
    if (card->used && fresh) {
        FUN_002b23d8(self, pane, index);
        return;
    }
    FUN_000143b0(name, DAT_00302fe4, index);
    ShowFace(CardSprite(self, pane, name), card);
    if (fresh) {
        FUN_000143b0(name, DAT_00303064, index);
        FUN_000ffb3c(CardSprite(self, pane, name), 0);
        FUN_000143b0(name, DAT_00303070, index);
        FUN_000ffb3c(CardSprite(self, pane, name), 0);
        FUN_000143b0(name, DAT_00303028, index);
        FUN_000ffb3c(CardSprite(self, pane, name), 1);
        FUN_000143b0(name, DAT_0030303c, index);
        CardSprite(self, pane, name)->part->Show(1);
    } else {
        FUN_000143b0(name, DAT_00303064, index);
        FUN_000ffb3c(CardSprite(self, pane, name), 1);
        FUN_000143b0(name, DAT_00303070, index);
        FUN_000ffb3c(CardSprite(self, pane, name), 1);
        ResultIcons icons = DAT_0030304c;
        FUN_000143b0(name, DAT_00303028, index);
        int icon = icons.v[card->result - 1];
        CardSprite(self, pane, name)->SetIcon(icon);
        FUN_000143b0(name, DAT_0030303c, index);
        CardPart *part = CardSprite(self, pane, name)->part;
        FUN_0010f5d4(part, card->score);
        if (card->marked)
            part->SetColor(FUN_00218bf4());
        else
            part->SetColor(0x80808080);
    }
    FUN_000143b0(name, DAT_0030307c, index);
    FUN_000ffb3c(CardSprite(self, pane, name), 1);
    FUN_000143b0(name, DAT_00302ff0, index);
    CardPart *text = CardSprite(self, pane, name)->part;
    text->SetLayer(-2);
    text->SetDepth(1000000.0f);
    SetText(text, card->name1);
    FUN_000143b0(name, DAT_00303010, index);
    int rank = card->rank1;
    CardSprite(self, pane, name)->SetIcon(rank);
    if (card->doubles) {
        FUN_000143b0(name, DAT_00303000, index);
        SetText(CardSprite(self, pane, name)->part, card->name2);
        FUN_000143b0(name, DAT_00302fd0, index);
        CardSprite(self, pane, name)->SetIcon(1);
        FUN_000143b0(name, DAT_0030301c, index);
        int rank2 = card->rank2;
        CardSprite(self, pane, name)->SetIcon(rank2);
    } else {
        FUN_000143b0(name, DAT_00302fd0, index);
        CardSprite(self, pane, name)->SetIcon(0);
        FUN_000143b0(name, DAT_00303000, index);
        SetText(CardSprite(self, pane, name)->part, DAT_00303088);
        FUN_000143b0(name, DAT_0030301c, index);
        FUN_000ffb3c(CardSprite(self, pane, name), 1);
    }
    bool shown = false;
    FUN_000143b0(name, DAT_00302e9c, index);
    Sprite *win = CardSprite(self, pane, name);
    switch (self->blinkState) {
    case 1:
        if (self->blinkWait == 0 && self->blinkSprite == win) {
            FUN_000ffb3c(win, 1);
            shown = true;
        }
        break;
    }
    if (!shown) {
        if (card->result >= 4)
            FUN_000ffb3c(win, 0);
        else
            FUN_000ffb3c(win, 1);
    }
}
