/* HSTMATCH module=hstp_trans_main.prx start=0x002c20ac end=0x002c2838 symbol=FUN_002c20ac lang=c++ */
/* Reconstruction by an AI agent: port of battle_card_fill_002b2628.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
#include "hst/battle_cards.h"

extern "C" {
extern const char DAT_003ac098[];       /* "card%02d" */
extern const char DAT_003ac0a4[];       /* "c%d_winicon0" */
extern const char DAT_003ac21c[];       /* "c%d_keishiki_info0" */
extern const char DAT_003ac230[];       /* "c%d_npc0" */
extern const char DAT_003ac23c[];       /* "c%d_npc_name0" */
extern const char DAT_003ac24c[];       /* "c%d_npc_name1" */
extern const char DAT_003ac25c[];       /* "c%d_dani0" */
extern const char DAT_003ac268[];       /* "c%d_dani1" */
extern const char DAT_003ac274[];       /* "c%d_result_icon0" */
extern const char DAT_003ac288[];       /* "c%d_result_num0" */
extern const ResultIcons DAT_003ac298;
extern const char DAT_003ac2b0[];       /* "c%d_nosele0" */
extern const char DAT_003ac2bc[];       /* "c%d_nosele1" */
extern const char DAT_003ac2c8[];       /* "c%d_no_npc0" */
extern const char DAT_003ac2d4[];       /* "" */
void FUN_000143b0(char *, const char *, ...);
void FUN_00105470(Sprite *, bool);
Sprite *FUN_00108124(CardPart *, const char *name);
CardPart *FUN_00109304(void *panes, const char *name, int nth);
void FUN_00113a50(CardPart *);
void FUN_00116fd4(CardPart *, int);
unsigned FUN_0022810c(void);
void FUN_002c1e5c(CardScreen *, const char *pane, int index);
}

static inline bool Eq(int a, int b) { return a == b; }

static inline Sprite *CardSprite(CardScreen *self, const char *pane, const char *name)
{
    return FUN_00108124(FUN_00109304(self->panes, pane, 0), name);
}

static inline void SetText(CardPart *part, const char *text)
{
    part->text = text;
    part->align = 0;
    FUN_00113a50(part);
}

/* Shows sheet n of a portrait and hides the others. */
static inline void ShowOnly(CardPart *p, const int &n)
{
    for (int i = 0; i < p->count; i++)
        FUN_00105470(p->Sheet(i), i != n);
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
extern "C" void FUN_002c20ac(CardScreen *self, int page, int row, int index)
{
    CardRec *card = &self->pages[page].data[row];
    char pane[8];
    char name[64];
    FUN_000143b0(pane, DAT_003ac098, index);
    FUN_00109304(self->panes, pane, 0)->Show(0);
    bool fresh = Eq(card->result, 0);
    if (card->used && fresh) {
        FUN_002c1e5c(self, pane, index);
        return;
    }
    FUN_000143b0(name, DAT_003ac230, index);
    ShowFace(CardSprite(self, pane, name), card);
    if (fresh) {
        FUN_000143b0(name, DAT_003ac2b0, index);
        FUN_00105470(CardSprite(self, pane, name), 0);
        FUN_000143b0(name, DAT_003ac2bc, index);
        FUN_00105470(CardSprite(self, pane, name), 0);
        FUN_000143b0(name, DAT_003ac274, index);
        FUN_00105470(CardSprite(self, pane, name), 1);
        FUN_000143b0(name, DAT_003ac288, index);
        CardSprite(self, pane, name)->part->Show(1);
    } else {
        FUN_000143b0(name, DAT_003ac2b0, index);
        FUN_00105470(CardSprite(self, pane, name), 1);
        FUN_000143b0(name, DAT_003ac2bc, index);
        FUN_00105470(CardSprite(self, pane, name), 1);
        ResultIcons icons = DAT_003ac298;
        FUN_000143b0(name, DAT_003ac274, index);
        int icon = icons.v[card->result - 1];
        CardSprite(self, pane, name)->SetIcon(icon);
        FUN_000143b0(name, DAT_003ac288, index);
        CardPart *part = CardSprite(self, pane, name)->part;
        FUN_00116fd4(part, card->score);
        if (card->marked)
            part->SetColor(FUN_0022810c());
        else
            part->SetColor(0x80808080);
    }
    FUN_000143b0(name, DAT_003ac2c8, index);
    FUN_00105470(CardSprite(self, pane, name), 1);
    FUN_000143b0(name, DAT_003ac23c, index);
    CardPart *text = CardSprite(self, pane, name)->part;
    text->SetLayer(-2);
    text->SetDepth(1000000.0f);
    SetText(text, card->name1);
    FUN_000143b0(name, DAT_003ac25c, index);
    int rank = card->rank1;
    CardSprite(self, pane, name)->SetIcon(rank);
    if (card->doubles) {
        FUN_000143b0(name, DAT_003ac24c, index);
        SetText(CardSprite(self, pane, name)->part, card->name2);
        FUN_000143b0(name, DAT_003ac21c, index);
        CardSprite(self, pane, name)->SetIcon(1);
        FUN_000143b0(name, DAT_003ac268, index);
        int rank2 = card->rank2;
        CardSprite(self, pane, name)->SetIcon(rank2);
    } else {
        FUN_000143b0(name, DAT_003ac21c, index);
        CardSprite(self, pane, name)->SetIcon(0);
        FUN_000143b0(name, DAT_003ac24c, index);
        SetText(CardSprite(self, pane, name)->part, DAT_003ac2d4);
        FUN_000143b0(name, DAT_003ac268, index);
        FUN_00105470(CardSprite(self, pane, name), 1);
    }
    bool shown = false;
    FUN_000143b0(name, DAT_003ac0a4, index);
    Sprite *win = CardSprite(self, pane, name);
    switch (self->blinkState) {
    case 1:
        if (self->blinkWait == 0 && self->blinkSprite == win) {
            FUN_00105470(win, 1);
            shown = true;
        }
        break;
    }
    if (!shown) {
        if (card->result >= 4)
            FUN_00105470(win, 0);
        else
            FUN_00105470(win, 1);
    }
}
