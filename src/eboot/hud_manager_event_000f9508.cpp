/* HSTMATCH module=EBOOT.BIN start=0x000f9508 end=0x000fa884 symbol=FUN_000f9508 lang=c++ rodata=0x002c0cf8 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane at 0x54 is called hidden, which is what it means; exact match verified; names and types await human review. */
/* Match display: handles one event of the match (service, point, game, replay, result): makes and frees the panes, starts
   and hides them and resets their values. Always returns 0. */
#pragma inline_depth(8)
#pragma opt_unroll_loops off

#define GAUGES 11u
#define EFFECT_RECORDS 16u
#define COLOR_HIGH 0x80673376
#define COLOR_MIDDLE 0x8000427f
#define COLOR_LOW 0x801a1c75
#define MENU_CLOSED 11

struct Vec4 {
    float x, y, z, w;
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct Layer {
    virtual void Release();
    virtual void SetMode(int mode);
    virtual void Update();
    virtual void Unused3();
    virtual void SetColor(int color);
    char pad04[0x60 - 4];
    float x, y;                 /* 0x60 */
    char pad68[0x78 - 0x68];
    float alpha;                /* 0x78 */
};

/* One picture of a layout. */
struct Item {
    int color;                  /* 0x00 */
    short left, top;            /* 0x04 */
    short right, bottom;        /* 0x08 */
    char pad0c[0x24 - 0x0c];
    int frame, last_frame;      /* 0x24 */
    void SetFrame(int n) { frame = n; last_frame = n; }
    void SetLeft(short x)
    {
        short d = x - left;
        left = x;
        right += d;
    }
};

struct Pane {
    virtual ~Pane();
    virtual void Start();
    virtual void Update();
    char pad04[0x54 - 4];
};

/* Pane with a flag that is set while it is hidden. */
struct HidablePane : Pane {
    virtual ~HidablePane();
    bool hidden;                /* 0x54 */
    char pad55[3];
};

struct SlotPane : HidablePane {
    SlotPane();
    virtual ~SlotPane();
    char pad58[0x94 - 0x58];
};

struct SmallPane : HidablePane {
    SmallPane();
    virtual ~SmallPane();
    int unk58;
    int unk5c;
    Item *digit;                /* 0x60 */
    char pad64[0x6c - 0x64];
    int number;                 /* 0x6c */
    char pad70[0x74 - 0x70];
};

struct CoinPane : HidablePane {
    CoinPane();
    virtual ~CoinPane();
    char pad58[0xc0 - 0x58];
    int state;                  /* 0xc0 */
    bool first;                 /* 0xc4 */
    bool same_team;             /* 0xc5 */
    char padc6[0xc8 - 0xc6];
};

struct CallPane : HidablePane {
    char pad58[0x90 - 0x58];
    int game;                   /* 0x90 */
    bool IsNew(int round) const { return round != game; }
    float time;                 /* 0x94 */
};

struct TimePane : Pane {
    Layer *left;                /* 0x54 */
    Layer *right;               /* 0x58 */
    Layer *net;                 /* 0x5c */
};

struct SpeedPane : Pane {
    Layer *layer;               /* 0x54 */
    Item *mark[2];              /* 0x58 */
    char pad60[0x68 - 0x60];
    Layer *needle;              /* 0x68 */
    Layer *bar;                 /* 0x6c */
    float origin;               /* 0x70 */
    char pad74[0x78 - 0x74];
    bool hidden;                /* 0x78 */
    bool on;                    /* 0x79 */
    char pad7a[0x80 - 0x7a];
    float width;                /* 0x80 */
    float limit[3];             /* 0x84 */
    float target;               /* 0x90 */
    float current;              /* 0x94 */
};

struct Number;

struct ReportPane : Pane {
    Layer *layer;               /* 0x54 */
    char pad58[0x68 - 0x58];
    Number *number;             /* 0x68 */
    bool playing;               /* 0x6c */
    char pad6d[0x74 - 0x6d];
    float time;                 /* 0x74 */
    int value;                  /* 0x78 */
    char pad7c[0x84 - 0x7c];
    bool enabled;               /* 0x84 */
};

struct WaitPane : Pane {
    char pad54[0x84 - 0x54];
    bool on;                    /* 0x84 */
};

struct MainPane : Pane {
    char pad054[0xf0 - 0x54];
    Item *serve_mark[2];        /* 0x0f0 */
    Item *partner_mark[2];      /* 0x0f8 */
    char pad100[0x128 - 0x100];
    Item *point_a[2];           /* 0x128 */
    char pad130[0x138 - 0x130];
    Item *point_b[2];           /* 0x138 */
    char pad140[0x160 - 0x140];
    Item *game_shadow[2];       /* 0x160 */
    Item *game[2];              /* 0x168 */
    char pad170[0x1bc - 0x170];
    unsigned char at_limit;     /* 0x1bc */
    char pad1bd[0x1e0 - 0x1bd];
    int point_frame[4];         /* 0x1e0 */
    unsigned char match_point[2];       /* 0x1f0 */
    unsigned char set_point[2];         /* 0x1f2 */
    unsigned char game_point[2];        /* 0x1f4 */
    unsigned char other_point[2];       /* 0x1f6 */
    int blink;                  /* 0x1f8 */
    char pad1fc[0x208 - 0x1fc];
    int game_frame[2];          /* 0x208 */
};

/* One drawn effect of the emote pane (0x40 bytes). */
struct EffectRecord {
    bool used;                  /* 0x00 */
    int kind;                   /* 0x04 */
    int unk08, unk0c, unk10, unk14;
    int unk18[2];
    int unk20, unk24, unk28;
    float scale;                /* 0x2c */
    int unk30;
    int unk34[3];
};
struct EffectPane {
    char pad00[0xa0];
    EffectRecord record[EFFECT_RECORDS];    /* 0xa0 */
};

struct FadeSprite {
    bool fixed;                 /* 0x0 */
    bool shown;                 /* 0x1 */
    float alpha;                /* 0x4 */
};
struct HintSprite {
    bool fixed;                 /* 0x0 */
    bool shown;                 /* 0x1 */
    void *sprite;               /* 0x4 */
    float time;                 /* 0x8 */
};

struct GaugeEntry { float x, y, alpha; };
struct IconPane;
struct NameList;
struct Menu { char pad00[0x0c]; int state; };
struct MenuData;

struct HudManager : Pane {
    MainPane *main;             /* 0x54 */
    HidablePane *replay;        /* 0x58 */
    SlotPane *slots;            /* 0x5c */
    SmallPane *count;           /* 0x60 */
    CoinPane *coin;             /* 0x64 */
    CallPane *call;             /* 0x68 */
    TimePane *time;             /* 0x6c */
    SpeedPane *speed;           /* 0x70 */
    ReportPane *report;         /* 0x74 */
    WaitPane *wait;             /* 0x78 */
    FadeSprite *fade;           /* 0x7c */
    HintSprite *hint;           /* 0x80 */
    IconPane *icons;            /* 0x84 */
    EffectPane *effects;        /* 0x88 */
    NameList *names;            /* 0x8c */
    NameList *other_names;      /* 0x90 */
    Menu *menu;                 /* 0x94 */
    MenuData *menu_data;        /* 0x98 */
    Layer *gauge[GAUGES];       /* 0x9c */
    GaugeEntry entry[GAUGES];   /* 0xc8 */
    int tick;                   /* 0x14c */
    int unk150;                 /* 0x150 */
    bool unk154;                /* 0x154 */
    bool menu_open;             /* 0x155 */
    bool counted;               /* 0x156 */
};

struct Player {
    char pad000[0x144];
    int team;                   /* 0x144 */
    char pad148[0x428 - 0x148];
    float stamina_max;          /* 0x428 */
    float stamina_limit[3];     /* 0x42c */
    char pad438[0x43c - 0x438];
    float tired;                /* 0x43c */
};
struct Match {
    char pad00[0x70];
    Player *players[4];         /* 0x70 */
    Player *GetPlayer(int i) const { return players[i]; }
};
struct Rules {
    char pad00[0x45];
    unsigned char singles;      /* 0x45 */
    char pad46[0x50 - 0x46];
    int server;                 /* 0x50 */
    char pad54[0x5d - 0x54];
    unsigned char tie_break;    /* 0x5d */
    char pad5e[0x84 - 0x5e];
    unsigned char unk84;        /* 0x84 */
    unsigned char unk85;        /* 0x85 */
    char pad86[0xa0 - 0x86];
    unsigned game_team;         /* 0xa0 */
    unsigned set_team;          /* 0xa4 */
    char pada8[0xb8 - 0xa8];
    int games[2];               /* 0xb8 */
    bool IsDoubles() const { bool s = singles; return !s; }
    int Round() const { return games[0] + games[1]; }
};
struct Session {
    char pad000[0x198];
    int local_player;           /* 0x198 */
};
struct Stage { char pad00[0xf1]; unsigned char unkf1; };
struct Loader;
struct ModeScreen;
struct Fader;

extern "C" {
extern Loader DAT_0030ebf4;
extern Rules *DAT_00338b44;
extern Match *DAT_003386b0;
extern bool DAT_003386b8;               /* the players are on several machines */
extern Session *DAT_00338ac4;
extern Fader *DAT_00338c20;
extern ModeScreen *DAT_00338c24;
extern Stage *DAT_00340284;
extern short DAT_003418f0;
extern const GaugeEntry DAT_002c0c74[];
extern int DAT_002d7068;                /* frame of the digit 0 */
extern float DAT_002d7800;
extern float DAT_002d78a0, DAT_002d78a4; /* origin of the report pane */
extern const char DAT_002d8234[];       /* "Inpane" */
extern const char DAT_002d823c[];       /* "menu/010_inpane.xb" */
void FUN_00000020(const char *);
void FUN_00000028();
void FUN_0001cad0(Loader *, int, const char *);
void FUN_0001cb88(Loader *);
void *FUN_00000bcc(unsigned);
CoinPane *FUN_000eef78(void *);
SmallPane *FUN_000eed74(void *);
SlotPane *FUN_000eea78(void *);
bool FUN_000888dc(Match *);
unsigned char FUN_000dea20(Rules *, int team);
unsigned char FUN_000de51c(Rules *, int team);
unsigned char FUN_000de2c8(Rules *, int team);
unsigned char FUN_000de3f0(Rules *, int team);
unsigned char FUN_000def0c(Rules *);
unsigned char FUN_000defb4(Rules *);
unsigned char FUN_000df000(Rules *);
int FUN_000dbc04(Rules *);
void FUN_000f0e94(IconPane *, int, int);
void FUN_000f3640(MainPane *);
void FUN_000f3984(MainPane *, int);
void FUN_000f4068(MainPane *);
void FUN_000f4100(MainPane *);
void FUN_000f4cf0(MainPane *);
void FUN_000f4eb0(MainPane *);
void FUN_000f6b0c(NameList *, int);
void FUN_000fa98c(HudManager *);
void FUN_000fab94(HudManager *);
void FUN_000fb0d4(Fader *, int, int, int, int, const Vec4 &, int, int);
void FUN_000fbed0(ModeScreen *, int);
void FUN_000ffb3c(Item *, int hide);
void FUN_00103480(Pane *);
void FUN_00103628(Pane *, bool hide);
void FUN_001036f8(Pane *, bool hide);
void FUN_0010e5b8(Layer *, short, short, int, short, short, short, int);
void FUN_0010f5d4(Number *, int);
void FUN_001ea8c4(MenuData *, bool);
void FUN_001ea8d0(MenuData *, bool);
void FUN_001ea8dc(MenuData *);
void FUN_001ea8f0(MenuData *);
void FUN_001ea930(MenuData *, int);
void FUN_001eaa00(MenuData *, int);
void FUN_001eab18(MenuData *);
void FUN_001eab2c(MenuData *);
int FUN_001eaaf4(MenuData *, int);
void FUN_001ec488(Menu *, int, int);
void FUN_001ec518(Menu *, bool);
void FUN_001ec564(Menu *, int, int);
}

static inline int LocalPlayer() { return DAT_003386b8 && DAT_00338ac4 ? DAT_00338ac4->local_player : 0; }

static inline void Hide(HidablePane *pane)
{
    FUN_00103628(pane, true);
    pane->hidden = true;
}
template <class T> static inline void Free(T *&pane)
{
    if (pane) {
        Hide(pane);
        if (pane) {
            delete pane;
            pane = 0;
        }
    }
}
template <class T> static inline T *Make(T *(*ctor)(void *))
{
    void *p = FUN_00000bcc(sizeof(T));
    if (p)
        p = ctor(p);
    return (T *)p;
}

static inline void SetCount(SmallPane *pane, int number)
{
    pane->number = number;
    pane->digit->SetFrame(DAT_002d7068 + number);
}
static inline void StartCoin(CoinPane *pane, bool first, bool same_team)
{
    pane->state = 0;
    pane->first = first;
    pane->same_team = same_team;
}

static inline void SetWait(WaitPane *pane, bool on)
{
    pane->on = on;
    FUN_00103628(pane, on);
}
static inline void FixFade(FadeSprite *fade) { fade->fixed = true; }
static inline void FreeFade(FadeSprite *fade, bool doubles)
{
    if (doubles)
        fade->fixed = false;
}
static inline void FreeHint(HintSprite *hint, bool doubles)
{
    if (doubles) {
        hint->fixed = false;
        hint->shown = true;
    }
}
static inline void FixHint(HintSprite *hint)
{
    hint->fixed = true;
    hint->time = -1.0f;
}

static inline void MoveReport(ReportPane *pane, int x, int y)
{
    if (pane->enabled) {
        pane->layer->x = (float)x - DAT_002d78a0;
        pane->layer->y = (float)y - DAT_002d78a4;
        FUN_00103480(pane);
    }
}
static inline void PlaceReport(ReportPane *pane, int x, int y, float alpha)
{
    if (pane->enabled) {
        pane->layer->x = (float)x - DAT_002d78a0;
        pane->layer->y = (float)y - DAT_002d78a4;
        pane->layer->alpha = alpha;
        FUN_00103480(pane);
    }
}
static inline void PlayReport(ReportPane *pane)
{
    if (pane->enabled) {
        pane->time = 0.0f;
        pane->playing = true;
        FUN_00103628(pane, true);
    }
}
static inline void ShowReport(ReportPane *pane)
{
    if (pane->enabled) {
        pane->time = 1.0f;
        pane->playing = false;
        FUN_00103628(pane, false);
        FUN_0010f5d4(pane->number, pane->value);
    }
}

static inline void CopyPoints(MainPane *pane)
{
    pane->point_frame[0] = pane->point_a[0]->frame;
    pane->point_frame[1] = pane->point_a[1]->frame;
    pane->point_frame[2] = pane->point_b[0]->frame;
    pane->point_frame[3] = pane->point_b[1]->frame;
}
static inline void CopyGames(MainPane *pane)
{
    pane->game_shadow[0]->SetFrame(pane->game[0]->frame);
    pane->game_frame[0] = pane->game[0]->frame;
    pane->game_shadow[1]->SetFrame(pane->game[1]->frame);
    pane->game_frame[1] = pane->game[1]->frame;
}
static inline void MarkServer(MainPane *pane)
{
    for (int team = 0; team < 2; team++) {
        int server = DAT_00338b44->server;
        if (team == 0) {
            FUN_000ffb3c(pane->serve_mark[team], server != 0);
            if (DAT_00338b44->IsDoubles())
                FUN_000ffb3c(pane->partner_mark[team], server != 2);
        } else {
            FUN_000ffb3c(pane->serve_mark[team], server != 1);
            if (DAT_00338b44->IsDoubles())
                FUN_000ffb3c(pane->partner_mark[team], server != 3);
        }
    }
}
static inline void StartPoint(MainPane *pane)
{
    for (int team = 0; team < 2; team++) {
        pane->match_point[team] = FUN_000dea20(DAT_00338b44, team);
        pane->set_point[team] = FUN_000de51c(DAT_00338b44, team);
        pane->game_point[team] = FUN_000de2c8(DAT_00338b44, team);
        pane->other_point[team] = FUN_000de3f0(DAT_00338b44, team);
    }
    CopyPoints(pane);
    pane->Start();
}

static inline void ShowNet(TimePane *pane, bool replay)
{
    if (FUN_000888dc(DAT_003386b0) && replay)
        pane->net->SetMode(0);
    else
        pane->net->SetMode(1);
}

static inline void ResetEffects(EffectPane *pane)
{
    for (unsigned i = 0; i < EFFECT_RECORDS; i++) {
        EffectRecord *r = &pane->record[i];
        r->used = false;
        r->kind = 16;
        r->unk08 = 0;
        r->unk0c = -1;
        r->unk10 = 0;
        r->unk14 = 0;
        r->unk20 = 0;
        r->unk24 = 0;
        r->unk28 = 0;
        r->scale = 1.0f;
        r->unk30 = 0;
    }
}
static inline void ClearNames(HudManager *self)
{
    FUN_000f6b0c(self->names, 0);
    FUN_000f6b0c(self->other_names, 0);
}
static inline void HideGauges(HudManager *self)
{
    for (unsigned i = 0; i < GAUGES; i++)
        self->entry[i].alpha = 0.0f;
}
static inline void SetGauge(Layer *gauge, float x, float y, float alpha)
{
    gauge->x = x;
    gauge->y = y;
    gauge->alpha = alpha;
}

static inline void ShowSpeed(SpeedPane *pane)
{
    pane->layer->SetMode(0);
    pane->hidden = false;
}
static inline void SetSpeed(SpeedPane *pane, float speed)
{
    pane->current = speed;
    if (speed > 2.0f) {
        pane->needle->SetMode(0);
        FUN_0010e5b8(pane->needle, 0, 0, (int)speed, 7, 0, 0, 3);
    } else {
        pane->needle->SetMode(1);
    }
    if (speed >= pane->limit[1])
        pane->needle->SetColor(COLOR_HIGH);
    else if (speed >= pane->limit[0])
        pane->needle->SetColor(COLOR_MIDDLE);
    else
        pane->needle->SetColor(COLOR_LOW);
}
static inline void SetWidth(SpeedPane *pane, float width)
{
    pane->width = width * DAT_002d7800;
    FUN_0010e5b8(pane->bar, 0, 0, (int)(pane->width + 51.0f), 13, 0, 0, 3);
    pane->mark[0]->SetLeft((int)(pane->origin + pane->width / 3.0f));
    pane->mark[1]->SetLeft((int)(pane->origin + (pane->width / 3.0f) * 2.0f));
}
static inline void SetLimit(SpeedPane *pane, int i, float limit)
{
    pane->limit[i] = limit * DAT_002d7800;
    if (i < 2)
        pane->mark[i]->SetLeft((int)(pane->origin + pane->limit[i]));
}
static inline void SetTarget(SpeedPane *pane, float target, bool now)
{
    pane->target = target * DAT_002d7800;
    if (now)
        SetSpeed(pane, pane->target);
}

extern "C" int FUN_000f9508(HudManager *self, int event)
{
    switch (event) {
    case 0:
        FUN_000fa98c(self);
        FUN_00103480(self);
        break;
    case 4:
        FUN_00000020(DAT_002d8234);
        if (!self->coin) {
            FUN_0001cad0(&DAT_0030ebf4, 1, DAT_002d823c);
            CoinPane *pane = Make<CoinPane>(FUN_000eef78);
            self->coin = pane;
            Hide(pane);
            FUN_0001cb88(&DAT_0030ebf4);
        }
        if (self->counted) {
            if (!self->count) {
                FUN_0001cad0(&DAT_0030ebf4, 1, DAT_002d823c);
                SmallPane *pane = Make<SmallPane>(FUN_000eed74);
                self->count = pane;
                Hide(pane);
                FUN_0001cb88(&DAT_0030ebf4);
            }
        } else {
            if (!self->slots) {
                FUN_0001cad0(&DAT_0030ebf4, 1, DAT_002d823c);
                SlotPane *pane = Make<SlotPane>(FUN_000eea78);
                self->slots = pane;
                Hide(pane);
                FUN_0001cb88(&DAT_0030ebf4);
            }
        }
        if (self->slots)
            self->slots->Start();
        if (self->count) {
            int number = DAT_003418f0;
            self->count->Start();
            SetCount(self->count, number);
        }
        SetWait(self->wait, true);
        FixFade(self->fade);
        FixHint(self->hint);
        PlaceReport(self->report, (int)DAT_002d78a0, (int)DAT_002d78a4, 0.0f);
        PlayReport(self->report);
        FUN_000fbed0(DAT_00338c24, 1);
        FUN_00000028();
        break;
    case 5:
        Free(self->slots);
        Free(self->count);
        break;
    case 6:
        if (self->coin) {
            int local = 0;
            if (DAT_003386b8 && DAT_00338ac4)
                local = DAT_00338ac4->local_player;
            int team = DAT_003386b0->GetPlayer(local)->team;
            int first_team = DAT_003386b0->GetPlayer(0)->team;
            StartCoin(self->coin, local == 0, team == first_team);
            self->coin->Start();
        }
        break;
    case 7:
        Free(self->coin);
        self->call->Start();
        FUN_000f4cf0(self->main);
        CopyGames(self->main);
        break;
    case 8:
        if (self->call->IsNew(DAT_00338b44->Round()))
            self->call->Start();
        MarkServer(self->main);
        StartPoint(self->main);
        self->main->blink = 24;
        self->main->at_limit = FUN_000def0c(DAT_00338b44);
        ShowNet(self->time, false);
        ResetEffects(self->effects);
        ClearNames(self);
        self->unk154 = true;
        FUN_001ec518(self->menu, true);
        if (self->menu->state < MENU_CLOSED)
            FUN_001ec488(self->menu, 0, 0);
        {
            int first = FUN_001eaaf4(self->menu_data, 0);
            int second = FUN_001eaaf4(self->menu_data, 1);
            FUN_000f0e94(self->icons, first, second);
        }
        SetWait(self->wait, false);
        FreeFade(self->fade, DAT_00338b44->IsDoubles());
        FreeHint(self->hint, DAT_00338b44->IsDoubles());
        ShowSpeed(self->speed);
        {
            Player *player = DAT_003386b0->players[LocalPlayer()];
            float left = player->stamina_max - player->tired;
            SetWidth(self->speed, player->stamina_max);
            float limit[3];
            limit[0] = player->stamina_limit[0];
            limit[1] = player->stamina_limit[1];
            limit[2] = player->stamina_limit[2];
            limit[1] += limit[0];
            for (int i = 0; i < 3; i++)
                SetLimit(self->speed, i, limit[i]);
            SetTarget(self->speed, left, true);
        }
        ShowReport(self->report);
        MoveReport(self->report, (int)DAT_002d78a0, (int)DAT_002d78a4);
        break;
    case 9:
        FUN_000f4100(self->main);
        break;
    case 11:
        FUN_001ec518(self->menu, false);
        break;
    case 20:
        Hide(self->replay);
        CopyPoints(self->main);
        if (!FUN_000df000(DAT_00338b44) && !DAT_00338b44->tie_break)
            CopyGames(self->main);
        break;
    case 21:
        if (!FUN_000df000(DAT_00338b44) && !DAT_00338b44->tie_break) {
            FUN_000f4eb0(self->main);
            FUN_000fab94(self);
        }
        break;
    case 12:
        if (DAT_00338b44->game_team < 2) {
            HideGauges(self);
            FUN_001ea8c4(self->menu_data, true);
            FUN_001ea8d0(self->menu_data, false);
            FUN_001ea930(self->menu_data, 0);
            FUN_001eaa00(self->menu_data, -26);
            FUN_001eab18(self->menu_data);
            FUN_001ea8dc(self->menu_data);
        } else {
            for (unsigned i = 0; i < GAUGES; i++) {
                if (self->gauge[i])
                    SetGauge(self->gauge[i], DAT_002c0c74[i].x, DAT_002c0c74[i].y, DAT_002c0c74[i].alpha);
                self->entry[i].x = 0.0f;
                self->entry[i].y = 0.0f;
                self->entry[i].alpha = 1.0f;
            }
        }
        FUN_000f3984(self->main, 0);
        ResetEffects(self->effects);
        if (DAT_00338b44->game_team != 0 && DAT_00338b44->game_team != 1) {
            if (DAT_00338b44->unk84 || FUN_000defb4(DAT_00338b44) || FUN_000dbc04(DAT_00338b44) || DAT_00340284->unkf1 ||
                DAT_00338b44->unk85) {
                FUN_000fb0d4(DAT_00338c20, 16, 0, 0, 1, Vec4(0.0f, 0.0f, 0.0f, 1.0f), 0, 0);
                FUN_000fb0d4(DAT_00338c20, 4, 0, 0, 1, Vec4(0.0f, 0.0f, 0.0f, 1.0f), 0, 0);
            }
        }
        SetWait(self->wait, true);
        FixFade(self->fade);
        FixHint(self->hint);
        FUN_00103628(self->time, true);
        ShowReport(self->report);
        ShowSpeed(self->speed);
        SetSpeed(self->speed, self->speed->target);
        break;
    case 13:
        FUN_000fab94(self);
        ShowNet(self->time, false);
        FUN_001ea8c4(self->menu_data, false);
        FUN_001ea8d0(self->menu_data, true);
        FUN_001eab2c(self->menu_data);
        if (self->menu->state < MENU_CLOSED && DAT_00338b44->set_team < 2)
            self->menu_open = false;
        break;
    case 14:
        FUN_001036f8(self, true);
        self->entry[0].alpha = 0.0f;
        self->entry[1].alpha = 0.0f;
        self->entry[2].alpha = 0.0f;
        for (unsigned i = 7; i < GAUGES; i++)
            self->entry[i].alpha = 0.0f;
        self->replay->Start();
        self->unk154 = true;
        FUN_000fa98c(self);
        FUN_000f4068(self->main);
        if (!FUN_000df000(DAT_00338b44) && !DAT_00338b44->tie_break)
            FUN_000f4eb0(self->main);
        FUN_00103628(self->time, true);
        ShowNet(self->time, false);
        ResetEffects(self->effects);
        ClearNames(self);
        PlayReport(self->report);
        {
            SpeedPane *speed = self->speed;
            FUN_00103628(speed, true);
            speed->hidden = true;
        }
        break;
    case 22:
        ResetEffects(self->effects);
        ClearNames(self);
        break;
    case 15:
        FUN_001036f8(self, false);
        self->entry[0].alpha = 1.0f;
        self->entry[1].alpha = 1.0f;
        self->entry[2].alpha = 1.0f;
        FUN_000f4068(self->main);
        Hide(self->replay);
        break;
    case 18: {
        CallPane *call = self->call;
        Hide(call);
        call->time = 0.0f;
        ResetEffects(self->effects);
        ClearNames(self);
        if (self->menu->state < MENU_CLOSED)
            FUN_001ec564(self->menu, MENU_CLOSED, 0);
        HideGauges(self);
        FUN_001036f8(self, true);
        FUN_000f3640(self->main);
        FUN_000fbed0(DAT_00338c24, 0);
        break;
    }
    case 19:
        FUN_001036f8(self, false);
        FUN_000f3640(self->main);
        break;
    case 24:
        FUN_001ea8f0(self->menu_data);
        break;
    }
    self->tick = 0;
    return 0;
}
