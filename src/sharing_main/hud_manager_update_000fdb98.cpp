/* HSTMATCH module=hstp_trans_main.prx start=0x000fdb98 end=0x000fe984 symbol=FUN_000fdb98 lang=c++ */
/* Reconstruction by an AI agent: port of hud_manager_update_000f84a4.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane at 0x54 is called hidden, which is what it means; exact match verified; names and types await human review. */
/* One frame of the match display: slides the gauges out of the way during a rally, shows, hides and feeds the panes for the state of the match, and updates each of them. */
#pragma inline_depth(8)
#pragma opt_unroll_loops off

#define GAUGES 11u
#define DIGIT_BASE 10
#define ITEM_CLOCK 10           /* seconds: tens, ones, tenths, hundredths */
#define FRAMES_PER_SECOND 30.0f
#define MOTION_RECEIVE 148
#define COUNTDOWN_SECONDS 5.0f
#define ENTRY_DELAY 20

/* Match::mode */
#define MODE_4 4
#define MODE_5 5
#define MODE_6 6
#define MODE_7 7

/* Referee::state */
#define SERVE_READY 1
#define SERVE_TOSS 2
#define SERVE_4 4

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

struct Item {
    char pad00[0x24];
    int frame, last_frame;      /* 0x24 */
};

struct ItemDef {
    int layer;
    const char *name;
    int frame;
};

struct Pane {
    virtual void Release();
    virtual void SetMode(int mode);
    virtual void Update();
    char pad04[0x54 - 4];
};

struct ReplayPane : Pane {
    bool hidden;                /* 0x54 */
};

struct CallPane : Pane {
    bool hidden;                /* 0x54 */
    char pad55[0x94 - 0x55];
    float time;                 /* 0x94 */
    bool IsDone() const { return hidden || time <= 0.0f; }
};

struct TimePane : Pane {
    Layer *left;                /* 0x54 */
    Layer *right;               /* 0x58 */
    Layer *net;                 /* 0x5c */
    Layer *clock;               /* 0x60 */
    Item *item[16];             /* 0x64 */
    char pada4[0xac - 0xa4];
    int frame;                  /* 0xac */
    float alpha;                /* 0xb0 */
};

struct SpeedPane : Pane {
    char pad54[0x68 - 0x54];
    Layer *widget;              /* 0x68 */
    char pad6c[0x79 - 0x6c];
    bool on;                    /* 0x79 */
    char pad7a[0x84 - 0x7a];
    float low;                  /* 0x84 */
    float high;                 /* 0x88 */
    char pad8c[0x90 - 0x8c];
    float target;               /* 0x90 */
    float current;              /* 0x94 */
};

struct ReportPane : Pane {
    Layer *layer;               /* 0x54 */
    char pad58[0x6c - 0x58];
    bool playing;               /* 0x6c */
    char pad6d[0x74 - 0x6d];
    int time;                   /* 0x74 */
    char pad78[0x84 - 0x78];
    bool enabled;               /* 0x84 */
};

struct WaitPane : Pane {
    char pad54[0x90 - 0x54];
    int state;                  /* 0x90 */
    char pad94[0xa4 - 0x94];
    int value;                  /* 0xa4 */
};

struct EmotePane : Pane {
    char pad54[0x94 - 0x54];
    bool on;                    /* 0x94 */
};

struct MainPane : Pane {
    char pad54[0x1b8 - 0x54];
    Pane *score;                /* 0x1b8 */
};

struct ChatPane {
    virtual void Release();
    virtual void Update();
};

struct FadeSprite {
    bool fixed;                 /* 0x0 */
    bool shown;                 /* 0x1 */
    float alpha;                /* 0x4 */
};

struct GaugeEntry { float x, y, alpha; };

struct NameList;
struct Menu;
struct MenuData;

struct HudManager : Pane {
    MainPane *main;             /* 0x54 */
    ReplayPane *replay;         /* 0x58 */
    Pane *pane5c;               /* 0x5c */
    Pane *pane60;               /* 0x60 */
    Pane *pane64;               /* 0x64 */
    CallPane *call;             /* 0x68 */
    TimePane *time;             /* 0x6c */
    SpeedPane *speed;           /* 0x70 */
    ReportPane *report;         /* 0x74 */
    WaitPane *wait;             /* 0x78 */
    FadeSprite *fade;           /* 0x7c */
    void *sprite;               /* 0x80 */
    EmotePane *emote;           /* 0x84 */
    ChatPane *chat;             /* 0x88 */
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
};

struct Track {
    char pad00[0xf0];
    int motion;                 /* 0xf0 */
};

struct Model {
    char pad00[0x58];
    Track *track;               /* 0x58 */
    int Motion() const { return track ? track->motion : -1; }
};

struct Player {
    char pad000[0x428];
    float stamina;              /* 0x428 */
    char pad42c[0x43c - 0x42c];
    float tired;                /* 0x43c */
    char pad440[0x5bc - 0x440];
    Model *model;               /* 0x5bc */
};

struct Referee {
    char pad000[0x22c];
    int state;                  /* 0x22c */
};

struct Match {
    char pad00[0x3c];
    int mode;                   /* 0x3c */
    char pad40[0x68 - 0x40];
    unsigned char timed;        /* 0x68 */
    char pad69[0x6c - 0x69];
    int frames_left;            /* 0x6c */
    Player *players[4];         /* 0x70 */
    char pad80[0x88 - 0x80];
    Referee *referee;           /* 0x88 */
    int Mode() const { return mode; }
};

struct Rules {
    char pad00[0x45];
    bool singles;               /* 0x45 */
    char pad46[0x50 - 0x46];
    int server;                 /* 0x50 */
    char pad54[0x58 - 0x54];
    int wait_value;             /* 0x58 */
    char pad5c[0x5e - 0x5c];
    bool unk5e;
    bool unk5f;
    char pad60[0xa0 - 0x60];
    unsigned game_team;         /* 0xa0 */
};

struct Session {
    char pad000[0x198];
    int local_player;           /* 0x198 */
};

struct Emotes;

extern "C" {
extern Rules *DAT_003e1e84;
extern Match *DAT_003e19f0;
extern Emotes *DAT_003e47a0;
extern bool DAT_003e19f8;               /* the players are on several machines */
extern Session *DAT_003e1e04;
extern const GaugeEntry DAT_002d0ee4[];
extern float DAT_0037e678, DAT_0037e67c; /* origin of the report pane */
extern ItemDef DAT_0037e484[];
extern float DAT_0037e5d8;
float fabsf(float);
bool FUN_001259f4(Emotes *);
int FUN_001256c8(Emotes *, int);
bool FUN_00048958();
bool FUN_0008a034(Match *);
void FUN_001000c8(HudManager *);
void FUN_00108dac(Pane *);
void FUN_00108f54(Pane *, bool);
void FUN_00108a2c(Pane *);
void FUN_000fa810(MainPane *);
void FUN_001151c4(Layer *, short, short, short, short, short, short, int);
void FUN_000f78e8(ReportPane *, int);
void FUN_000fc270(NameList *);
void FUN_001faf34(Menu *);
void FUN_001f8e00(MenuData *);
}

static inline float Approach(float value, float goal, float rate, float limit)
{
    float d = goal - value;
    if (fabsf(d) >= limit)
        value = value + rate * d;
    else
        value = goal;
    return value;
}

static inline int LocalPlayer() { return DAT_003e19f8 && DAT_003e1e04 ? DAT_003e1e04->local_player : 0; }

static inline void PlayReport(ReportPane *pane)
{
    if (pane->enabled) {
        pane->time = 0;
        pane->playing = true;
        FUN_00108f54(pane, true);
    }
}

static inline void PlaceReport(ReportPane *pane, float x, int y)
{
    if (pane->enabled) {
        if (pane->layer->x != x - DAT_0037e678 || pane->layer->y != (float)y - DAT_0037e67c) {
            pane->layer->x = x - DAT_0037e678;
            pane->layer->y = (float)y - DAT_0037e67c;
            pane->layer->alpha = 1.0f;
            FUN_00108dac(pane);
        }
    }
}

static inline void ShowWait(WaitPane *pane)
{
    if (pane->state != 0)
        pane->value = DAT_003e1e84->wait_value;
    pane->state = 0;
}

static inline void SetDigit(TimePane *pane, int place, int digit)
{
    int base = DAT_0037e484[ITEM_CLOCK + place].frame;
    int frame = base + digit;
    Item *item = pane->item[ITEM_CLOCK + place];
    item->frame = frame;
    item->last_frame = frame;
}

static inline void ShowClock(TimePane *pane, float seconds)
{
    pane->clock->SetMode(0);
    pane->left->SetMode(1);
    pane->right->SetMode(1);
    pane->frame = 0;
    pane->alpha = 1.0f;
    int digit[4] = {0};
    digit[0] = (int)(seconds / 10.0f) % DIGIT_BASE;
    digit[1] = (int)seconds % DIGIT_BASE;
    digit[2] = (int)(10.0f * seconds) % DIGIT_BASE;
    digit[3] = (int)(100.0f * seconds) % DIGIT_BASE;
    SetDigit(pane, 0, digit[0]);
    SetDigit(pane, 1, digit[1]);
    SetDigit(pane, 2, digit[2]);
    SetDigit(pane, 3, digit[3]);
}

static inline void ShowNet(TimePane *pane, bool replay)
{
    if (FUN_0008a034(DAT_003e19f0) && replay)
        pane->net->SetMode(0);
    else
        pane->net->SetMode(1);
}

static inline void SetSpeed(SpeedPane *pane, float speed)
{
    pane->current = speed;
    if (speed > 2.0f) {
        pane->widget->SetMode(0);
        FUN_001151c4(pane->widget, 0, 0, (short)speed, 7, 0, 0, 3);
    } else {
        pane->widget->SetMode(1);
    }
    if (speed >= pane->high)
        pane->widget->SetColor(0x80673376);
    else if (speed >= pane->low)
        pane->widget->SetColor(0x8000427f);
    else
        pane->widget->SetColor(0x801a1c75);
}

static inline void UpdateFade(FadeSprite *fade)
{
    if (!fade->fixed)
        fade->alpha = Approach(fade->alpha, fade->shown ? 1.0f : 0.0f, 0.3f, 0.01f);
}

static inline void UpdateSpeed(SpeedPane *pane, float need, int mode)
{
    pane->target = need;
    if (mode == MODE_6)
        SetSpeed(pane, pane->target);
}

extern "C" void FUN_000fdb98(HudManager *self)
{
    int server = DAT_003e1e84->server;
    Model *model = DAT_003e19f0->players[server]->model;
    Referee *referee = DAT_003e19f0->referee;
    bool busy = FUN_001259f4(DAT_003e47a0);
    bool resting = (referee->state != SERVE_READY && referee->state != SERVE_TOSS) || !self->call->IsDone() || busy ||
                   model->Motion() == MOTION_RECEIVE;
    self->emote->on = self->gauge[0]->alpha <= 0.0f && self->call->IsDone() && !busy &&
                      (DAT_003e19f0->mode == MODE_4 || DAT_003e19f0->mode == MODE_5);

    bool moved[GAUGES];
    if (busy) {
        FUN_001000c8(self);
    } else {
        for (int i = 0; i < GAUGES; i++) {
            moved[i] = false;
            if (resting || (i >= 4 && i < 8)) {
                Layer *gauge = self->gauge[i];
                if (gauge) {
                    moved[i] = gauge->x != self->entry[i].x || gauge->y != self->entry[i].y || gauge->alpha != self->entry[i].alpha;
                    gauge->x = Approach(gauge->x, self->entry[i].x, 0.6f, 1.0f);
                    gauge->y = Approach(gauge->y, self->entry[i].y, 0.6f, 1.0f);
                    gauge->alpha = Approach(gauge->alpha, self->entry[i].alpha, 0.6f, 0.01f);
                }
            } else {
                Layer *gauge = self->gauge[i];
                if (gauge) {
                    moved[i] = 0.0f != gauge->x || 0.0f != gauge->y || 1.0f != gauge->alpha;
                    gauge->x = Approach(gauge->x, 0.0f, 0.3f, 1.0f);
                    gauge->y = Approach(gauge->y, 0.0f, 0.3f, 1.0f);
                    gauge->alpha = Approach(gauge->alpha, 1.0f, 0.3f, 0.01f);
                }
            }
        }
    }
    if (moved[0])
        FUN_00108dac(self->main);
    if (moved[8] || moved[9])
        FUN_00108dac(self->main->score);
    if (moved[10])
        FUN_00108dac(self->report);

    if (self->report->enabled) {
        switch (DAT_003e19f0->mode) {
        case MODE_7:
        case MODE_4:
            break;
        case MODE_5:
        case MODE_6:
            if (DAT_003e19f0->mode == MODE_6 && DAT_003e1e84->game_team <= 1)
                PlaceReport(self->report, 0.0f, (int)((DAT_003e1e84->singles ? 171.0f : 143.0f) - 32.0f));
            else
                PlayReport(self->report);
            break;
        }
    }

    switch (DAT_003e19f0->Mode()) {
    case MODE_4:
        if (self->tick >= ENTRY_DELAY && !FUN_00048958()) {
            for (unsigned i = 0; i < GAUGES; i++) {
                self->entry[i].y = DAT_002d0ee4[i].y;
                self->entry[i].x = DAT_002d0ee4[i].x;
                self->entry[i].alpha = DAT_002d0ee4[i].alpha;
            }
        }
        break;
    case MODE_5:
    case MODE_7:
    case MODE_6: {
        ShowNet(self->time, self->replay->hidden);
        break;
    }
    }

    if (self->wait) {
        if (busy)
            self->wait->state = 2;
        else if (resting) {
            if (referee->state == SERVE_4 || DAT_003e1e84->unk5e || DAT_003e1e84->unk5f || DAT_003e19f0->mode != MODE_4 ||
                !self->call->IsDone())
                self->wait->state = 2;
            else
                ShowWait(self->wait);
        } else {
            ShowWait(self->wait);
        }
    }
    self->fade->shown = !resting;

    float seconds = (float)DAT_003e19f0->frames_left / FRAMES_PER_SECOND;
    bool own_serve = DAT_003e19f0->timed;
    if (own_serve)
        own_serve = server == LocalPlayer();
    if (own_serve && seconds <= COUNTDOWN_SECONDS && DAT_003e19f0->mode == MODE_4 &&
        referee->state != SERVE_4 && self->call->IsDone()) {
        ShowClock(self->time, seconds);
        PlayReport(self->report);
    } else {
        self->time->clock->SetMode(1);
    }

    FUN_00108a2c(self);
    self->replay->Update();
    if (self->pane5c)
        self->pane5c->Update();
    if (self->pane60)
        self->pane60->Update();
    if (self->pane64)
        self->pane64->Update();
    self->call->Update();
    if (self->gauge[0]->alpha > 0.01f) {
        self->main->Update();
        FUN_000fa810(self->main);
    }
    self->emote->Update();
    self->time->Update();

    Player *player = DAT_003e19f0->players[LocalPlayer()];
    float rest = player->stamina - player->tired;
    UpdateSpeed(self->speed, rest * DAT_0037e5d8, DAT_003e19f0->mode);
    self->speed->on = !busy && self->call->IsDone();
    self->speed->Update();
    FUN_000f78e8(self->report, FUN_001256c8(DAT_003e47a0, 0));
    self->report->Update();
    self->wait->Update();
    UpdateFade(self->fade);
    self->chat->Update();
    FUN_000fc270(self->names);
    FUN_000fc270(self->other_names);
    if (self->menu_open)
        FUN_001faf34(self->menu);
    else
        FUN_001f8e00(self->menu_data);
    FUN_00108dac(self);
    ++self->tick;
}
