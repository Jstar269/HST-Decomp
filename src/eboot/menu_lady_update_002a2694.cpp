/* HSTMATCH module=EBOOT.BIN start=0x002a2694 end=0x002a3720 symbol=FUN_002a2694 lang=c++ rodata=0x002cc028 helpers=FUN_002a0b30@0x002a0b30-0x002a0b5c */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* One frame of the main menu's character: she stands and blinks, says the lines of a group, shows the lobby pane, speaks
   a voice, or holds the letter. */
/* Log call, empty in this build. */
extern "C" {
static void FUN_002a0b30(...)
{
}
}

#include "hst/menu_lady.h"

struct Pad {
    char pad00[0x8b];
    signed char st0 : 2;
    signed char st1 : 2;
    signed char st2 : 2;
    signed char st3 : 2;
};

extern "C" {
extern char DAT_0034179c[];
extern void *DAT_0034a120;
extern void *DAT_0034a664;
extern void *DAT_003415ac;
extern Pad *DAT_002cfc8c;
extern const char DAT_00300770[];   /* "MenuLady::SetVoice(%d): m_voice_slot = %d\n" */

int FUN_0001342c(void);
bool FUN_002a10d8(MenuLady *, int track);
void FUN_002a165c(MenuLady *, int face);
bool FUN_001d9cd0(void *);
void FUN_002a1398(MenuLady *, int track, int motion);
void FUN_00058ddc(MenuLady *, int, int);
void FUN_00058ec4(float, MenuLady *, int);
void FUN_00059084(MenuLady *, int);
void FUN_00057bc0(MenuLady *, int, int, float, float, float);
void FUN_00057b58(float, MenuLady *, int, int);
void FUN_002a2488(MenuLady *, int state);
void FUN_002a1898(MenuLady *, TalkRow *, unsigned char);
void FUN_002217b8(LobbyModels *);
void FUN_0021ca68(LobbyPane *);
int FUN_001b2bb8(void *, int);
bool FUN_001b1f7c(void *, int);
void FUN_002a4488(MenuLady *);
bool FUN_002a0370(void *);
void FUN_00102c54(void *);
int FUN_0022c928(int);
void FUN_001d1bf0(UiPart *);
void FUN_001d2124(UiPart *);
void FUN_001d61e4(void *);
void FUN_00114fb8(void *);
void FUN_002a41cc(LetterUi *);
void FUN_000ffca4(LetterRect *);
void FUN_001d4088(LetterRect *, float, float);
void FUN_001d4310(LetterRect *, short, short);
int FUN_002a41ac(void);
void FUN_001b1c44(void *, int);
void FUN_002a1f60(LetterUi *, int);
void FUN_0022c8d8(int, int);
void FUN_002334e0(void *);
void FUN_00059174(MenuLady *);
void FUN_0005f0d8(MenuLady *);
void FUN_002a2694(MenuLady *);
}

/* Lets the pane that plays end; true once it has. */
inline bool LobbyView::Advance()
{
    switch (shown) {
    case 2:
        if (models->IsDone()) {
            FUN_002217b8(models);
            return true;
        }
        break;
    case 0:
    case 1:
    default:
        if (pane->IsDone()) {
            FUN_0021ca68(pane);
            return true;
        }
        break;
    }
    return false;
}

/* Closes and opens the eyes, with a random pause between two blinks. */
static inline void Blink(MenuLady *self)
{
    if (FUN_002a10d8(self, 0)) {
        if (self->blinkWait > 0) {
            self->blinking = 0;
        } else {
            self->blinking = 1;
            self->blinkWait = FUN_0001342c() % 150 + 150;
        }
        FUN_002a165c(self, self->face);
    }
}

static inline void StartMotion(MenuLady *self, int motion)
{
    self->motion = motion;
    if (motion == MOTION_SPECIAL) {
        FUN_00057bc0(self, 1, -1, 0.0f, 0.0f, 0.0f);
        FUN_00057b58(0.0f, self, 1, motion);
    } else {
        FUN_002a1398(self, 1, motion);
    }
    FUN_00058ddc(self, 1, 1);
    FUN_00058ec4(1.0f, self, 1);
    FUN_00059084(self, 1);
}

static inline void StandStill(MenuLady *self)
{
    self->motion = MOTION_STAND;
    FUN_002a1398(self, 1, MOTION_STAND);
    FUN_00058ddc(self, 1, 1);
    FUN_00058ec4(1.0f, self, 1);
    FUN_00059084(self, 1);
}

/* Says another group of lines (the inlined body of the group setter). */
static inline void SetGroup(MenuLady *self, int group, int nextGroup)
{
    if (self->state != LADY_LETTER) {
        self->prevGroup = self->group;
        self->group = group;
        self->nextGroup = nextGroup;
        FUN_002a2488(self, LADY_TALK);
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
    if (self->state == LADY_VOICE && self->frame > self->voiceFrame && FUN_002a10d8(self, 1))
        StandStill(self);
}

void FUN_002a2694(MenuLady *self)
{
    switch (self->state) {
    case LADY_IDLE:
        Blink(self);
        if (self->playing == 0) {
            if (self->idleWait <= 0) {
                self->idleWait = FUN_0001342c() % 12 * 30 + 120;
                FUN_002a165c(self, 1);
                if (!FUN_001d9cd0(DAT_0034a120)) {
                    StartMotion(self, MOTION_WAIT);
                } else {
                    if (self->idleMotion == MOTION_LOOK)
                        self->idleMotion = MOTION_LOOK_BACK;
                    else
                        self->idleMotion = MOTION_LOOK;
                    StartMotion(self, self->idleMotion);
                }
            }
        } else if (FUN_002a10d8(self, 1)) {
            FUN_002a165c(self, 0);
            StandStill(self);
        }
        break;
    case LADY_TALK:
        Blink(self);
        self->busy = self->balloon->openFrames < 4;
        if (!self->busy && !self->closed) {
            self->closed = 1;
            FUN_002a165c(self, self->face);
        }
        if (!self->balloon->IsOpen()) {
            if (self->talk->Kind(self->group, self->line) > 0) {
                FUN_002a2488(self, LADY_VIEW);
            } else {
                self->line++;
                if (self->line < self->talk->Count(self->group)) {
                    FUN_002a1898(self, self->talk->Row(self->group, self->line), 0);
                } else if (self->nextGroup != 0) {
                    SetGroup(self, self->nextGroup, 0);
                } else {
                    FUN_002a165c(self, 0);
                    StandStill(self);
                    FUN_002a2488(self, LADY_IDLE);
                }
            }
        }
        if (FUN_002a10d8(self, 1))
            StandStill(self);
        break;
    case LADY_TALK_END:
        Blink(self);
        self->busy = self->balloon->openFrames < 4;
        if (!self->busy) {
            self->face = 0;
            FUN_002a165c(self, self->face);
        }
        if (!self->balloon->IsOpen()) {
            self->line++;
            if (self->line < self->talk->Count(self->group)) {
                FUN_002a1898(self, self->talk->Row(self->group, self->line), 0);
            } else {
                StandStill(self);
                FUN_002a2488(self, LADY_IDLE);
            }
        }
        if (FUN_002a10d8(self, 1))
            StandStill(self);
        break;
    case LADY_VIEW: {
        LobbyView *view = self->view;
        view->pane->Update();
        view->models->Update();
        if (self->view->Advance()) {
            self->line++;
            if (self->line < self->talk->Count(self->group)) {
                FUN_002a1898(self, self->talk->Row(self->group, self->line), 0);
                self->state = LADY_TALK;
            } else {
                StandStill(self);
                FUN_002a2488(self, LADY_IDLE);
            }
        }
        if (FUN_002a10d8(self, 1))
            StandStill(self);
        break;
    }
    case LADY_VOICE:
        if (self->frame == self->voiceFrame) {
            self->voiceSlot = FUN_001b2bb8(DAT_0034179c, self->event);
            switch (self->event) {
            case 30:
            case 26:
            case 27:
            case 28:
            case 32:
                self->blinking = 1;
                FUN_002a165c(self, 1);
                break;
            }
            FUN_002a0b30(DAT_00300770, self->event, self->voiceSlot);
        }
        Blink(self);
        switch (self->event) {
        case 24:
            if (!FUN_001b1f7c(DAT_0034179c, self->voiceSlot)) {
                if (self->frame > 40)
                    FUN_002a2488(self, LADY_IDLE);
            }
            break;
        case 30:
            if (self->frame > self->voiceFrame) {
                if (!FUN_001b1f7c(DAT_0034179c, self->voiceSlot)) {
                    self->busy = 0;
                    FUN_002a165c(self, 0);
                    FUN_002a4488(self);
                    if (!IsTalking(self))
                        FUN_002a2488(self, LADY_IDLE);
                }
            }
            EndVoiceMotion(self);
            break;
        case 26:
        case 27:
        case 28:
        case 32:
            if (self->frame > self->voiceFrame) {
                if (!FUN_001b1f7c(DAT_0034179c, self->voiceSlot)) {
                    self->busy = 0;
                    FUN_002a165c(self, 0);
                    if (self->event == 32)
                        SetGroup(self, self->group, self->nextGroup);
                    else
                        FUN_002a2488(self, LADY_IDLE);
                }
            }
            EndVoiceMotion(self);
            break;
        case 25:
        case 29:
        case 31:
        default:
            if (self->frame > self->voiceFrame) {
                if (!FUN_001b1f7c(DAT_0034179c, self->voiceSlot)) {
                    self->busy = 0;
                    FUN_002a165c(self, 0);
                    StandStill(self);
                    switch (self->event) {
                    case 30:
                        if (FUN_002a10d8(self, 1)) {
                            FUN_002a4488(self);
                            if (!IsTalking(self))
                                FUN_002a2488(self, LADY_IDLE);
                        }
                        break;
                    case 33:
                        if (self->frame >= 40) {
                            SetGroup(self, self->group, self->nextGroup);
                            if (!IsTalking(self))
                                FUN_002a2488(self, LADY_IDLE);
                        }
                        break;
                    default:
                        FUN_002a2488(self, LADY_IDLE);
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
        if (!FUN_002a0370(DAT_003415ac)) {
            ((LetterModel *)letter->model)->SetPicture(1);
        } else {
            ((LetterModel *)letter->model)->SetPicture(0);
            switch (letter->state) {
            case LETTER_STATE_1:
                letter->model->x += 0.5f * (0.0f - letter->model->x);
                FUN_00102c54(letter->model);
                if (FUN_0022c928(7)) {
                    FUN_001d1bf0(letter->key10);
                    FUN_001d61e4(letter->assign10);
                } else {
                    FUN_001d2124(letter->key10);
                    FUN_00114fb8(letter->assign10);
                    if (DAT_002cfc8c->st3 == 0)
                        FUN_002a41cc(letter);
                }
                break;
            case LETTER_STATE_2:
                letter->blend += 0.5f * (1.0f - letter->blend);
                FUN_000ffca4(letter->letter);
                FUN_001d4088(letter->letter, letter->blend, letter->blend);
                letter->unk34 += 0.5f * (letter->unk30 - letter->unk34);
                letter->unk36 += 0.5f * (letter->unk32 - letter->unk36);
                FUN_001d4310(letter->letter, letter->unk34, letter->unk36);
                if (letter->unk08 >= 8) {
                    if (FUN_002a41ac()) {
                        FUN_001b1c44(DAT_0034179c, 15);
                        FUN_002a41ac();
                        FUN_002a1f60(letter, LETTER_STATE_1);
                        if (FUN_0022c928(7)) {
                            FUN_0022c8d8(7, 0);
                            FUN_002334e0(DAT_0034a664);
                        }
                    }
                }
                if (letter->unk08 >= 8) {
                    FUN_001d2124(letter->key30);
                    FUN_00114fb8(letter->assign30);
                }
                break;
            }
            letter->unk08++;
        }
        break;
    }
    }
    FUN_00059174(self);
    FUN_0005f0d8(self);
    self->balloon->Update();
    self->frame++;
    self->blinkWait--;
    self->idleWait--;
}
