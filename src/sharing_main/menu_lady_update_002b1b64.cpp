/* HSTMATCH module=hstp_trans_main.prx start=0x002b1b64 end=0x002b2e38 symbol=FUN_002b1b64 lang=c++ rodata=0x002dc0c8 helpers=FUN_002aff58@0x002aff58-0x002aff84 */
/* Reconstruction by an AI agent: port of menu_lady_update_002a2694.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One frame of the main menu's character: she stands and blinks, says the lines of a group, shows the lobby pane, speaks
   a voice, or holds the letter. */
#include "hst/letter_ui.h"

/* One line the character can say. */
struct TalkRow {
    const char *text;
    int face;
    int motion;
    int kind;               /* 0xc 0..3: none, I, S, E */
};

/* The groups of lines. */
struct TalkTable {
    int rowCount;
    TalkRow *rows;
    int groupCount;
    int first[64];          /* 0x0c first row of each group */
    int Count(int group) const;
    TalkRow *Row(int group, int index);
    int Kind(int group, int index) const;
};

/* Speech balloon. */
struct Balloon {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    char pad004[0x54 - 4];
    int state;              /* 0x054 0 and 4: closed */
    char pad058[0x17c - 0x58];
    int openFrames;         /* 0x17c */
    bool IsOpen() const { return state != 0 && state != 4; }
};

struct FadePart {
    char pad00[0x78];
    float level;            /* 0x78 */
};

struct LobbyPane {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    char pad04[0x64 - 4];
    int motion;             /* 0x64 negative when it stands still */
    FadePart *fade;         /* 0x68 */
    bool IsDone() const { return motion < 0 || fade->level <= 0.0f; }
};

struct LobbyModels {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    char pad04[0x5c - 4];
    int motion;             /* 0x5c */
    FadePart *fade;         /* 0x60 */
    bool IsDone() const { return motion < 0 || fade->level <= 0.0f; }
};

struct LobbyView {
    LobbyPane *pane;
    LobbyModels *models;
    int shown;              /* 0x8 which of the two plays */
    bool Advance();
};

/* Model of the letter screen: its third virtual takes the picture it shows. */
struct LetterModel {
    virtual void v0();
    virtual void v1();
    virtual void SetPicture(int);
};

enum { LADY_IDLE, LADY_TALK, LADY_VIEW, LADY_VOICE, LADY_TALK_END, LADY_LETTER };

enum { MOTION_STAND = 0, MOTION_WAIT = 10, MOTION_LOOK = 11, MOTION_LOOK_BACK = 12, MOTION_SPECIAL = 14 };

/* Animated character of the main menu. */
struct MenuLady {
    char pad000[0x124];
    int playing;            /* 0x124 */
    char pad128[0x1b0 - 0x128];
    int state;              /* 0x1b0 LADY_ */
    int frame;              /* 0x1b4 frames in this state */
    int group;              /* 0x1b8 lines she says */
    int nextGroup;
    int prevGroup;
    int line;               /* 0x1c4 */
    Balloon *balloon;       /* 0x1c8 */
    TalkTable *talk;        /* 0x1cc */
    LetterUi *letter;       /* 0x1d0 */
    LobbyView *view;        /* 0x1d4 */
    int blinkWait;          /* 0x1d8 */
    int face;               /* 0x1dc */
    int motion;             /* 0x1e0 */
    unsigned char busy;     /* 0x1e4 */
    unsigned char blinking; /* 0x1e5 */
    char pad1e6[2];
    int event;              /* 0x1e8 */
    int voiceSlot;          /* 0x1ec */
    int idleWait;           /* 0x1f0 */
    int idleMotion;         /* 0x1f4 */
    int voiceFrame;         /* 0x1f8 */
    unsigned char closed;   /* 0x1fc */
};

struct Pad {
    char pad00[0x8b];
    signed char st0 : 2;
    signed char st1 : 2;
    signed char st2 : 2;
    signed char st3 : 2;
};

extern "C" {
extern char DAT_003eaad8[];
extern void *DAT_003f3458;
extern void *DAT_003f3994;
extern void *DAT_003ea8ec;
extern Pad *DAT_003751d4;
extern const char DAT_002dc344[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002dc330[];   /* "label < m_label_num" */
extern const char DAT_002dc320[];   /* "menu_lady.cpp" */
extern const char DAT_002dc3e4[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002dc3d0[];   /* "label < m_label_num" */
extern const char DAT_002dc3c0[];   /* "menu_lady.cpp" */
extern const char DAT_002dc394[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002dc380[];   /* "index < m_row_num" */
extern const char DAT_002dc370[];   /* "menu_lady.cpp" */
extern const char DAT_002dc494[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002dc480[];   /* "label < m_label_num" */
extern const char DAT_002dc470[];   /* "menu_lady.cpp" */
extern const char DAT_002dc444[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002dc430[];   /* "index < m_row_num" */
extern const char DAT_002dc420[];   /* "menu_lady.cpp" */
extern const char DAT_002dc410[];   /* "stamp_id = %d\n" */
extern const char DAT_003a97a0[];   /* "MenuLady::SetVoice(%d): m_voice_slot = %d\n" */

int FUN_0001342c(void);
bool FUN_002b04e4(MenuLady *, int track);
void FUN_002b0a68(MenuLady *, int face);
bool FUN_001e7d88(void *);
void FUN_002b07a4(MenuLady *, int track, int motion);
void FUN_00059ac0(MenuLady *, int, int);
void FUN_00059ba8(float, MenuLady *, int);
void FUN_00059d68(MenuLady *, int);
void FUN_00058814(MenuLady *, int, int, float, float, float);
void FUN_000587ac(float, MenuLady *, int, int);
void FUN_002b1820(MenuLady *, int state);
void FUN_002b0ca4(MenuLady *, TalkRow *, unsigned char);
void FUN_00230d2c(LobbyModels *);
void FUN_0022bfdc(LobbyPane *);
int FUN_001c0ce8(void *, int);
bool FUN_001c0010(void *, int);
void FUN_002b3ba0(MenuLady *);
bool FUN_002af6b4(void *);
void FUN_00108558(void *);
int FUN_0023c4c8(int);
void FUN_001df9f4(UiPart *);
void FUN_001dff28(UiPart *);
void FUN_001e3fe8(void *);
void FUN_0011fc80(void *);
void FUN_002b38e4(LetterUi *);
void FUN_001055d8(LetterRect *);
void FUN_001e1e8c(LetterRect *, float, float);
void FUN_001e2114(LetterRect *, short, short);
int FUN_002b38c4(void);
void FUN_001bfc3c(void *, int);
void FUN_002b136c(LetterUi *, int);
void FUN_0023c434(int, int);
void FUN_002435e0(void *);
void FUN_00059e58(MenuLady *);
void FUN_0005fec8(MenuLady *);
void FUN_002b1b64(MenuLady *);
}

/* Log call, empty in this build. */
extern "C" {
static void FUN_002aff58(...)
{
}
}

inline int TalkTable::Count(int group) const
{
    if (!(group < groupCount)) {
        FUN_002aff58(DAT_002dc344, DAT_002dc330, DAT_002dc320, 580);
        for (;;) {
        }
    }
    return first[group + 1] - first[group];
}

inline TalkRow *TalkTable::Row(int group, int index)
{
    if (!(group < groupCount)) {
        FUN_002aff58(DAT_002dc3e4, DAT_002dc3d0, DAT_002dc3c0, 594);
        for (;;) {
        }
    }
    index += first[group];
    if (!(index < rowCount)) {
        FUN_002aff58(DAT_002dc394, DAT_002dc380, DAT_002dc370, 596);
        for (;;) {
        }
    }
    return &rows[index];
}



inline int TalkTable::Kind(int group, int index) const
{
    if (!(group < groupCount)) {
        FUN_002aff58(DAT_002dc494, DAT_002dc480, DAT_002dc470, 602);
        for (;;) {
        }
    }
    group = first[group];           /* now the first row of the group */
    index += group;
    if (!(index < rowCount)) {
        FUN_002aff58(DAT_002dc444, DAT_002dc430, DAT_002dc420, 604);
        for (;;) {
        }
    }
    int kind = rows[index].kind;
    if (kind > 0)
        FUN_002aff58(DAT_002dc410, kind);
    return kind;
}

/* Lets the pane that plays end; true once it has. */
inline bool LobbyView::Advance()
{
    switch (shown) {
    case 2:
        if (models->IsDone()) {
            FUN_00230d2c(models);
            return true;
        }
        break;
    case 0:
    case 1:
    default:
        if (pane->IsDone()) {
            FUN_0022bfdc(pane);
            return true;
        }
        break;
    }
    return false;
}

/* Closes and opens the eyes, with a random pause between two blinks. */
static inline void Blink(MenuLady *self)
{
    if (FUN_002b04e4(self, 0)) {
        if (self->blinkWait > 0) {
            self->blinking = 0;
        } else {
            self->blinking = 1;
            self->blinkWait = FUN_0001342c() % 150 + 150;
        }
        FUN_002b0a68(self, self->face);
    }
}

static inline void StartMotion(MenuLady *self, int motion)
{
    self->motion = motion;
    if (motion == MOTION_SPECIAL) {
        FUN_00058814(self, 1, -1, 0.0f, 0.0f, 0.0f);
        FUN_000587ac(0.0f, self, 1, motion);
    } else {
        FUN_002b07a4(self, 1, motion);
    }
    FUN_00059ac0(self, 1, 1);
    FUN_00059ba8(1.0f, self, 1);
    FUN_00059d68(self, 1);
}

static inline void StandStill(MenuLady *self)
{
    self->motion = MOTION_STAND;
    FUN_002b07a4(self, 1, MOTION_STAND);
    FUN_00059ac0(self, 1, 1);
    FUN_00059ba8(1.0f, self, 1);
    FUN_00059d68(self, 1);
}

/* Says another group of lines (the inlined body of the group setter). */
static inline void SetGroup(MenuLady *self, int group, int nextGroup)
{
    if (self->state != LADY_LETTER) {
        self->prevGroup = self->group;
        self->group = group;
        self->nextGroup = nextGroup;
        FUN_002b1820(self, LADY_TALK);
    }
}

/* She talks, or the letter waits for its answer. */
static inline int IsTalking(MenuLady *self)
{
    int talking = 1;
    if ((unsigned)(self->state - 1) > 2) {
        int letter = self->state == LADY_LETTER;
        if (letter)
            letter = self->letter->state == LETTER_STATE_2;
        if (!letter)
            talking = 0;
    }
    return talking;
}

/* Back to the standing motion after a voice. */
static inline void EndVoiceMotion(MenuLady *self)
{
    if (self->state == LADY_VOICE && self->frame > self->voiceFrame && FUN_002b04e4(self, 1))
        StandStill(self);
}

void FUN_002b1b64(MenuLady *self)
{
    switch (self->state) {
    case LADY_IDLE:
        Blink(self);
        if (self->playing == 0) {
            if (self->idleWait <= 0) {
                self->idleWait = FUN_0001342c() % 12 * 30 + 120;
                FUN_002b0a68(self, 1);
                if (!FUN_001e7d88(DAT_003f3458)) {
                    StartMotion(self, MOTION_WAIT);
                } else {
                    if (self->idleMotion == MOTION_LOOK)
                        self->idleMotion = MOTION_LOOK_BACK;
                    else
                        self->idleMotion = MOTION_LOOK;
                    StartMotion(self, self->idleMotion);
                }
            }
        } else if (FUN_002b04e4(self, 1)) {
            FUN_002b0a68(self, 0);
            StandStill(self);
        }
        break;
    case LADY_TALK:
        Blink(self);
        self->busy = self->balloon->openFrames < 4;
        if (!self->busy && !self->closed) {
            self->closed = 1;
            FUN_002b0a68(self, self->face);
        }
        if (!self->balloon->IsOpen()) {
            if (self->talk->Kind(self->group, self->line) > 0) {
                FUN_002b1820(self, LADY_VIEW);
            } else {
                self->line++;
                if (self->line < self->talk->Count(self->group)) {
                    FUN_002b0ca4(self, self->talk->Row(self->group, self->line), 0);
                } else if (self->nextGroup != 0) {
                    SetGroup(self, self->nextGroup, 0);
                } else {
                    FUN_002b0a68(self, 0);
                    StandStill(self);
                    FUN_002b1820(self, LADY_IDLE);
                }
            }
        }
        if (FUN_002b04e4(self, 1))
            StandStill(self);
        break;
    case LADY_TALK_END:
        Blink(self);
        self->busy = self->balloon->openFrames < 4;
        if (!self->busy) {
            self->face = 0;
            FUN_002b0a68(self, self->face);
        }
        if (!self->balloon->IsOpen()) {
            self->line++;
            if (self->line < self->talk->Count(self->group)) {
                FUN_002b0ca4(self, self->talk->Row(self->group, self->line), 0);
            } else {
                StandStill(self);
                FUN_002b1820(self, LADY_IDLE);
            }
        }
        if (FUN_002b04e4(self, 1))
            StandStill(self);
        break;
    case LADY_VIEW: {
        LobbyView *view = self->view;
        view->pane->Update();
        view->models->Update();
        if (self->view->Advance()) {
            self->line++;
            if (self->line < self->talk->Count(self->group)) {
                FUN_002b0ca4(self, self->talk->Row(self->group, self->line), 0);
                self->state = LADY_TALK;
            } else {
                StandStill(self);
                FUN_002b1820(self, LADY_IDLE);
            }
        }
        if (FUN_002b04e4(self, 1))
            StandStill(self);
        break;
    }
    case LADY_VOICE:
        if (self->frame == self->voiceFrame) {
            self->voiceSlot = FUN_001c0ce8(DAT_003eaad8, self->event);
            switch (self->event) {
            case 30:
            case 26:
            case 27:
            case 28:
            case 32:
                self->blinking = 1;
                FUN_002b0a68(self, 1);
                break;
            }
            FUN_002aff58(DAT_003a97a0, self->event, self->voiceSlot);
        }
        Blink(self);
        switch (self->event) {
        case 24:
            if (!FUN_001c0010(DAT_003eaad8, self->voiceSlot)) {
                if (self->frame > 40)
                    FUN_002b1820(self, LADY_IDLE);
            }
            break;
        case 30:
            if (self->frame > self->voiceFrame) {
                if (!FUN_001c0010(DAT_003eaad8, self->voiceSlot)) {
                    self->busy = 0;
                    FUN_002b0a68(self, 0);
                    FUN_002b3ba0(self);
                    if (!IsTalking(self))
                        FUN_002b1820(self, LADY_IDLE);
                }
            }
            EndVoiceMotion(self);
            break;
        case 26:
        case 27:
        case 28:
        case 32:
            if (self->frame > self->voiceFrame) {
                if (!FUN_001c0010(DAT_003eaad8, self->voiceSlot)) {
                    self->busy = 0;
                    FUN_002b0a68(self, 0);
                    if (self->event == 32)
                        SetGroup(self, self->group, self->nextGroup);
                    else
                        FUN_002b1820(self, LADY_IDLE);
                }
            }
            EndVoiceMotion(self);
            break;
        case 25:
        case 29:
        case 31:
        default:
            if (self->frame > self->voiceFrame) {
                if (!FUN_001c0010(DAT_003eaad8, self->voiceSlot)) {
                    self->busy = 0;
                    FUN_002b0a68(self, 0);
                    StandStill(self);
                    switch (self->event) {
                    case 30:
                        if (FUN_002b04e4(self, 1)) {
                            FUN_002b3ba0(self);
                            if (!IsTalking(self))
                                FUN_002b1820(self, LADY_IDLE);
                        }
                        break;
                    case 33:
                        if (self->frame >= 40) {
                            SetGroup(self, self->group, self->nextGroup);
                            if (!IsTalking(self))
                                FUN_002b1820(self, LADY_IDLE);
                        }
                        break;
                    default:
                        FUN_002b1820(self, LADY_IDLE);
                        break;
                    }
                }
            }
            EndVoiceMotion(self);
            break;
        }
        break;
    case LADY_LETTER: {
        LetterUi *letter = self->letter;
        if (!FUN_002af6b4(DAT_003ea8ec)) {
            ((LetterModel *)letter->model)->SetPicture(1);
        } else {
            ((LetterModel *)letter->model)->SetPicture(0);
            switch (letter->state) {
            case LETTER_STATE_1:
                letter->model->x += 0.5f * (0.0f - letter->model->x);
                FUN_00108558(letter->model);
                if (FUN_0023c4c8(7)) {
                    FUN_001df9f4(letter->key10);
                    FUN_001e3fe8(letter->assign10);
                } else {
                    FUN_001dff28(letter->key10);
                    FUN_0011fc80(letter->assign10);
                    if (DAT_003751d4->st3 == 0)
                        FUN_002b38e4(letter);
                }
                break;
            case LETTER_STATE_2:
                letter->blend += 0.5f * (1.0f - letter->blend);
                FUN_001055d8(letter->letter);
                FUN_001e1e8c(letter->letter, letter->blend, letter->blend);
                letter->unk34 += 0.5f * (letter->unk30 - letter->unk34);
                letter->unk36 += 0.5f * (letter->unk32 - letter->unk36);
                FUN_001e2114(letter->letter, letter->unk34, letter->unk36);
                if (letter->unk08 >= 8) {
                    if (FUN_002b38c4()) {
                        FUN_001bfc3c(DAT_003eaad8, 15);
                        FUN_002b38c4();
                        FUN_002b136c(letter, LETTER_STATE_1);
                        if (FUN_0023c4c8(7)) {
                            FUN_0023c434(7, 0);
                            FUN_002435e0(DAT_003f3994);
                        }
                    }
                }
                if (letter->unk08 >= 8) {
                    FUN_001dff28(letter->key30);
                    FUN_0011fc80(letter->assign30);
                }
                break;
            }
            letter->unk08++;
        }
        break;
    }
    }
    FUN_00059e58(self);
    FUN_0005fec8(self);
    self->balloon->Update();
    self->frame++;
    self->blinkWait--;
    self->idleWait--;
}
