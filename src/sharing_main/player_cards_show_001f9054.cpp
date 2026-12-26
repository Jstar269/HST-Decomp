/* HSTMATCH module=hstp_trans_main.prx start=0x001f9054 end=0x001f92a4 symbol=FUN_001f9054 lang=c++ */
/* Reconstruction by an AI agent: port of player_cards_show_001eadb0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
enum { CARD_PLAYERS = 4, CARD_PANES = 7, SINGLES_PLAYERS = 2, LAST_SINGLES_PANE = 2, FIRST_DOUBLES_PANE = 3, LAST_DOUBLES_PANE = 6 };

struct Vec4 { float x, y, z, w; } __attribute__((aligned(16)));

struct PlayerSlot {
    char pad00[0xe4];
    char name[0x120 - 0xe4];            /* 0xe4 */
};

struct Text {
    char pad00[0xf8];
    const char *text;                   /* 0x0f8 */
    char padfc[0x118 - 0xfc];
    unsigned shadow;                    /* 0x118 */
    Vec4 shadowColor;                   /* 0x120 */
    char pad130[8];
    int align;                          /* 0x138 */
};

struct Pane {
    virtual void Draw();
    virtual void Hide(int hidden);
};

struct Rule {
    char pad00[0x45];
    unsigned char singles;              /* 0x45 */
};

struct PlayerCards {
    char pad000[0x54];
    Pane *pane[CARD_PANES];             /* 0x054 */
    char pad070[0x284 - 0x70];
    Text *singlesName[SINGLES_PLAYERS]; /* 0x284 */
    Text *doublesName[CARD_PLAYERS];    /* 0x28c */
};

extern "C" {
extern Rule *DAT_003e1e84;
extern PlayerSlot DAT_003eaaf0[];
bool FUN_000e3144(Rule *);
void FUN_00113a50(Text *);
void FUN_000224c0(Vec4 *out, const Vec4 *v, float s);
void FUN_001f92a4(PlayerCards *, int player, bool doubles);
}

static inline Vec4 Scale(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_000224c0(&r, &v, s);
    return r;
}
static inline void SetShadow(Text *text, unsigned c)
{
    text->shadow = c;
    Vec4 v;
    v.x = (float)(c & 0xff);
    v.y = (float)((c >> 8) & 0xff);
    v.z = (float)((c >> 16) & 0xff);
    v.w = (float)((c >> 24) & 0xff);
    text->shadowColor = Scale(v, 0.008f);
}
static inline void SetText(Text *text, const char *s, int align)
{
    text->text = s;
    text->align = align;
    FUN_00113a50(text);
}

/* Shows the cards of a singles or a doubles match and fills one for each player. */
extern "C" void FUN_001f9054(PlayerCards *self)
{
    FUN_000e3144(DAT_003e1e84);
    bool doubles = !DAT_003e1e84->singles;
    for (unsigned i = 1; i < CARD_PANES; i++)
        self->pane[i]->Hide(1);
    if (!doubles) {
        for (int i = 1; i <= LAST_SINGLES_PANE; i++)
            self->pane[i]->Hide(0);
    } else {
        for (int i = FIRST_DOUBLES_PANE; i <= LAST_DOUBLES_PANE; i++)
            self->pane[i]->Hide(0);
    }
    if (!doubles) {
        for (int i = 0; i < SINGLES_PLAYERS; i++) {
            SetText(self->singlesName[i], DAT_003eaaf0[i].name, 1);
            SetShadow(self->singlesName[i], 0x80808080);
            FUN_001f92a4(self, i, false);
        }
    } else {
        for (int i = 0; i < CARD_PLAYERS; i++) {
            SetText(self->doublesName[i], DAT_003eaaf0[i].name, 1);
            SetShadow(self->doublesName[i], 0x80808080);
            FUN_001f92a4(self, i, true);
        }
    }
}
