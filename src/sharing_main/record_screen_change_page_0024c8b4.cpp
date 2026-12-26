/* HSTMATCH module=hstp_trans_main.prx start=0x0024c8b4 end=0x0024d81c symbol=FUN_0024c8b4 lang=c++ */
/* Reconstruction by an AI agent: port of record_screen_change_page_0023c71c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Fills the page of the player record screen that is selected now: the overview (level gauge, titles, three collection rates), the
   table of the statistics, the bar graph of the shots, and the list of the medals with its two counters; then marks the selected
   tab and prints its help text. */
struct Sprite {
    int pad0;
    short x0, y0, x1, y1;
    char pad0c[0x24 - 0x0c];
    int frame;           /* 0x24 */
    int lastFrame;       /* 0x28 */
    void SetFrame(int n)
    {
        frame = n;
        lastFrame = n;
    }
    short Width() const { return x1 - x0; }
    short Height() const { return y1 - y0; }
};

struct Widget {
    virtual void v0();
    virtual void Hide(int hide);
    virtual void Enable(int on);
    char pad4[0xd8 - 4];
    int count;           /* 0xd8 of a scroll bar */
    int pageRows;        /* 0xdc */
    char pade0[0xf8 - 0xe0];
    const char *str;     /* 0xf8 of a text */
    char padfc[0x138 - 0xfc];
    int align;           /* 0x138 */
    void Set(const char *s, int a);
};

struct Item {
    Sprite *spr;
    int base;
    char pad8[0x0c];
    void ShowPicture(int n) { spr->frame = spr->lastFrame + n; }
    void SetPicture(int n) { spr->SetFrame(base + n); }
};

struct Label {
    Sprite *spr;
    Widget *text;        /* 0x04 */
    int unk08;
};

struct Quad {
    int x[4];
    int y[4];
};

struct Page {
    char pad0[0x0c];
    Widget *panes[7];    /* 0x0c */
    char pad28[4];
    Item items[203];     /* 0x2c */
    Label labels[14];    /* 0x1008 */
    Label numbers[21];   /* 0x10b0 */
    char pad11ac[0x0c];
    void *tabs;          /* 0x11b8 */
    Widget *bar;         /* 0x11bc */
    char pad11c0[0x14c4 - 0x11c0];
    Quad graph[20];      /* 0x14c4 */
    bool drawGraph;      /* 0x1744 */
    char pad1745[7];
    int gaugeWidth;      /* 0x174c */
    void *help;          /* 0x1750 */
};

struct Stats {
    unsigned char single;    /* 0x00 */
    unsigned char dual;      /* 0x01 */
    char pad02[6];
    int points;              /* 0x08 */
    char pad0c[0x20 - 0x0c];
    int wins;                /* 0x20 */
    int losses;              /* 0x24 */
    char pad28[0x2004 - 0x28];
    unsigned speeds[34];     /* 0x2004 */
    unsigned shots;          /* 0x208c */
};

struct SaveData {
    char pad0[0x1054];
    int title;               /* 0x1054 */
    char pad1058[0x1378 - 0x1058];
    Stats stats;             /* 0x1378 */
    Stats *GetStats() { return &stats; }
};

struct Profile {
    char pad0[0x20];
    char name[1];            /* 0x20 */
};

struct Medal {
    unsigned char kind;
    char pad1[0x13];
};

struct Block {
    char pad0[0x1058];
    Medal medals[40];
};

struct Game {
    char pad0[0x17f4];
    int page;                /* 0x17f4 */
    int range;               /* 0x17f8 */
    int rank;                /* 0x17fc */
    char pad1800[0x1824 - 0x1800];
    int level;               /* 0x1824 */
    float progress;          /* 0x1828 */
    char pad182c[4];
    int medals;              /* 0x1830 */
};

extern "C" {
Game *FUN_00248e90(void);
Block *FUN_00177d4c(void);
void FUN_00113a50(Widget *w);
void FUN_00105470(Sprite *s, int hide);
const char *FUN_0020d1e0(int cat, int sub, int n);
void FUN_00116fd4(Widget *w, int n);
void FUN_001177b4(Widget *w, float n, bool sign);
int FUN_001cea04(SaveData *s, int kind);
int FUN_001cf72c(SaveData **s, unsigned kind);
void FUN_0024d848(Page *self, int n);
void FUN_0024dc50(Page *self, int n);
int FUN_001cab58(Stats *s);
int FUN_001cac78(Stats *s);
float FUN_001ca7f4(Stats *s);
float FUN_001ca890(Stats *s);
float FUN_001ca92c(Stats *s);
float FUN_001ca9c8(Stats *s);
float FUN_001caa6c(Stats *s);
float FUN_001cab4c(Stats *s);
float FUN_001cad98(Stats *s);
float FUN_001caf78(Stats *s);
float FUN_001cb158(Stats *s);
float FUN_001cb338(Stats *s);
float FUN_001cb560(Stats *s);
float FUN_001cb794(Stats *s);
void FUN_0024d81c(const char *fmt, ...);
bool FUN_002bc4e4(int medal);
void FUN_0024e004(Page *self, unsigned char flag, int first);
void FUN_00111b58(void *tabs, int n, int flag);
void FUN_0011988c(void *help, const char *s, int force);
extern SaveData *DAT_003eb004;
extern Profile *DAT_003ea8e8;
extern int DAT_002daa50[3];
extern char DAT_0039de58[];
extern char DAT_0039de64[];
}

inline void Widget::Set(const char *s, int a)
{
    str = s;
    align = a;
    FUN_00113a50(this);
}

static inline void SetScrollRange(Page *self, Game *game, int pageRows)
{
    Widget *bar = self->bar;
    bar->count = game->medals;
    bar->pageRows = pageRows;
}

static inline Medal *GetMedal(int id)
{
    Block *b = FUN_00177d4c();
    if (id >= 0) {
        if (id < 40)
            return &b->medals[id];
    }
    return 0;
}

static inline void ShowNumber(Label *shown, int n)
{
    Label *label = shown;
    label->text->Hide(0);
    FUN_00116fd4(label->text, n);
}

/* One number for the singles column and one for the doubles column. */
static inline void SetPair(Page *self, int row, int b, int a)
{
    FUN_00116fd4(self->numbers[4 + row].text, a);
    FUN_00116fd4(self->numbers[12 + row].text, b);
}

static inline void SetPair(Page *self, int row, float b, float a)
{
    FUN_001177b4(self->numbers[4 + row].text, a, false);
    FUN_001177b4(self->numbers[12 + row].text, b, false);
}

/* Two digits; a leading zero is hidden. */
static inline void ShowCounter(Item *digits, int n)
{
    int unit = 10;
    for (int i = 0; i < 2; i++) {
        int digit = n / unit;
        if (i == 0 && digit == 0) {
            FUN_00105470(digits[i].spr, 1);
        } else {
            FUN_00105470(digits[i].spr, 0);
            digits[i].ShowPicture(digit);
        }
        n %= unit;
        unit /= 10;
    }
}

extern "C" void FUN_0024c8b4(Page *self)
{
    Stats *stats = DAT_003eb004->GetStats();
    int page = FUN_00248e90()->page;
    self->drawGraph = false;
    self->bar->Enable(1);
    switch (page) {
    case 0: {
        self->panes[2]->Hide(0);
        self->panes[3]->Hide(1);
        self->panes[4]->Hide(1);
        self->panes[5]->Hide(1);
        self->panes[6]->Hide(1);
        self->labels[0].text->Set(DAT_003ea8e8->name, 0);
        self->labels[1].text->Set(FUN_0020d1e0(14, 0, DAT_003eb004->title), 1);
        int points = stats->points;
        if (stats->single == 0) {
            FUN_00105470(self->items[115].spr, 0);
            self->numbers[0].text->Hide(1);
            FUN_00105470(self->items[119].spr, 0);
        } else {
            ShowNumber(&self->numbers[0], points);
            FUN_00105470(self->items[115].spr, 1);
            FUN_00105470(self->items[119].spr, 0);
        }
        for (int i = 0; i < 3; i++) {
            int kind = DAT_002daa50[i];
            int have = FUN_001cea04(DAT_003eb004, kind);
            int all = FUN_001cf72c(&DAT_003eb004, kind);
            FUN_00105470(self->items[116 + i].spr, 1);
            if (have == all) {
                FUN_00105470(self->items[123 + i].spr, 0);
                FUN_00105470(self->items[120 + i].spr, 1);
                self->numbers[1 + i].text->Hide(1);
            } else {
                FUN_00105470(self->items[123 + i].spr, 1);
                FUN_00105470(self->items[120 + i].spr, 0);
                ShowNumber(&self->numbers[1 + i], have * 100 / all);
            }
        }
        int level = FUN_00248e90()->level + 1;
        float progress = FUN_00248e90()->progress;
        Item *tens = &self->items[127];
        Item *ones = &self->items[128];
        if (level / 10 > 0) {
            FUN_00105470(tens->spr, 0);
            tens->spr->frame = tens->spr->lastFrame + level / 10;
            FUN_00105470(ones->spr, 0);
            ones->spr->frame = ones->spr->lastFrame + level % 10;
        } else {
            FUN_00105470(tens->spr, 0);
            tens->spr->frame = tens->spr->lastFrame + level % 10;
            FUN_00105470(ones->spr, 1);
        }
        Sprite *gauge = self->items[126].spr;
        gauge->x1 = gauge->x0 + (int)((float)self->gaugeWidth * progress);
        FUN_0024d848(self, FUN_00248e90()->range);
        FUN_0024dc50(self, FUN_00248e90()->rank);
        break;
    }
    case 1: {
        self->panes[0]->Hide(1);
        self->panes[1]->Hide(1);
        self->panes[2]->Hide(1);
        self->panes[3]->Hide(0);
        self->panes[4]->Hide(1);
        self->panes[5]->Hide(1);
        self->panes[6]->Hide(1);
        if ((stats->single | stats->dual) == 0) {
            for (int i = 135; i <= 150; i++)
                FUN_00105470(self->items[i].spr, 0);
            for (int i = 4; i <= 19; i++)
                self->numbers[i].text->Hide(1);
            for (int i = 151; i <= 166; i++)
                FUN_00105470(self->items[i].spr, 1);
        } else {
            for (int i = 135; i <= 150; i++)
                FUN_00105470(self->items[i].spr, 1);
            for (int i = 151; i <= 166; i++)
                FUN_00105470(self->items[i].spr, 0);
            SetPair(self, 0, FUN_001cab58(stats), stats->wins);
            SetPair(self, 1, FUN_001cac78(stats), stats->losses);
            SetPair(self, 2, FUN_001cad98(stats), FUN_001ca7f4(stats));
            SetPair(self, 3, FUN_001caf78(stats), FUN_001ca890(stats));
            SetPair(self, 4, FUN_001cb158(stats), FUN_001ca92c(stats));
            SetPair(self, 5, FUN_001cb338(stats), FUN_001ca9c8(stats));
            SetPair(self, 6, FUN_001cb560(stats), FUN_001caa6c(stats));
            SetPair(self, 7, FUN_001cb794(stats), FUN_001cab4c(stats));
        }
        break;
    }
    case 2: {
        self->panes[0]->Hide(1);
        self->panes[1]->Hide(1);
        self->panes[2]->Hide(1);
        self->panes[3]->Hide(1);
        self->panes[4]->Hide(0);
        self->panes[5]->Hide(1);
        self->panes[6]->Hide(1);
        unsigned shots = stats->shots;
        if (shots == 0)
            shots = 1;
        int full = 100;
        if ((stats->single | stats->dual) == 0) {
            ShowNumber(&self->numbers[20], 0);
            self->drawGraph = false;
        } else {
            ShowNumber(&self->numbers[20], shots);
            if (shots != 0) {
                self->drawGraph = true;
                Sprite *frame = self->items[169].spr;
                int left = frame->x0;
                int width = frame->Width();
                int height = frame->Height();
                int bottom = frame->y1;
                float most = 0.0f;
                float scale;
                for (int i = 0; i < 19; i++) {
                    float part = (float)stats->speeds[i] / (float)shots;
                    if (most < part)
                        most = part;
                }
                if (most > 0.75f) {
                    scale = 1.0f;
                } else if (most > 0.5f) {
                    scale = 1.3333334f;
                    full = 75;
                } else if (most > 0.25f) {
                    scale = 2.0f;
                    full = 50;
                } else {
                    scale = 4.0f;
                    full = 25;
                }
                FUN_0024d81c(DAT_0039de58, shots);
                for (int i = 0; i < 18; i++) {
                    int top0 = bottom - (int)((float)height * (scale * (float)stats->speeds[i] / (float)shots));
                    int top1 = bottom - (int)((float)height * (scale * (float)stats->speeds[i + 1] / (float)shots));
                    int x0 = left + width * i / 18;
                    int x1 = left + width * (i + 1) / 18;
                    FUN_0024d81c(DAT_0039de64, stats->speeds[i]);
                    if (i == 17)
                        FUN_0024d81c(DAT_0039de64, stats->speeds[i + 1]);
                    self->graph[i].x[0] = x0;
                    self->graph[i].x[1] = x0;
                    self->graph[i].x[2] = x1;
                    self->graph[i].x[3] = x1;
                    self->graph[i].y[0] = top0;
                    self->graph[i].y[1] = bottom;
                    self->graph[i].y[2] = bottom;
                    self->graph[i].y[3] = top1;
                }
            } else {
                self->drawGraph = false;
            }
        }
        Item *upper = &self->items[170];
        Item *lower = &self->items[172];
        FUN_00105470(self->items[171].spr, 1);
        if (full == 25)
            upper->spr->frame = upper->spr->lastFrame + 1;
        else if (full == 50)
            upper->spr->frame = upper->spr->lastFrame + 2;
        else if (full == 75)
            upper->spr->frame = upper->spr->lastFrame + 3;
        else
            upper->spr->frame = upper->spr->lastFrame + 4;
        lower->spr->frame = lower->spr->lastFrame;
        break;
    }
    case 3: {
        self->panes[0]->Hide(1);
        self->panes[1]->Hide(1);
        self->panes[2]->Hide(1);
        self->panes[3]->Hide(1);
        self->panes[4]->Hide(1);
        self->panes[5]->Hide(0);
        self->panes[6]->Hide(0);
        self->bar->Enable(0);
        SetScrollRange(self, FUN_00248e90(), 9);
        Item *have = &self->items[190];
        Item *all = &self->items[192];
        Item *complete = &self->items[189];
        Item *slash = &self->items[194];
        int won = 0;
        for (int i = 0; i < 40; i++) {
            if (FUN_002bc4e4(i)) {
                Medal *m = GetMedal(i);
                if (m->kind == 4 || m->kind == 5)
                    won++;
            }
        }
        if (won == FUN_00248e90()->medals) {
            for (int i = 0; i < 2; i++) {
                FUN_00105470(have[i].spr, 1);
                FUN_00105470(all[i].spr, 1);
            }
            FUN_00105470(complete->spr, 1);
            FUN_00105470(slash->spr, 0);
        } else {
            ShowCounter(have, won);
            ShowCounter(all, FUN_00248e90()->medals);
            FUN_00105470(complete->spr, 0);
            FUN_00105470(slash->spr, 1);
        }
        FUN_0024e004(self, 0, 0);
        break;
    }
    }
    for (int i = 0; i < 4; i++) {
        Item *off = &self->items[1 + i];
        Item *on = &self->items[5 + i];
        if (i == page) {
            FUN_00105470(on->spr, 1);
            FUN_00105470(off->spr, 0);
        } else {
            FUN_00105470(on->spr, 0);
            FUN_00105470(off->spr, 1);
        }
        on->SetPicture(i);
        off->SetPicture(i);
    }
    FUN_00111b58(self->tabs, page, 0);
    if (self->help != 0)
        FUN_0011988c(self->help, FUN_0020d1e0(18, 13, page), 0);
}
