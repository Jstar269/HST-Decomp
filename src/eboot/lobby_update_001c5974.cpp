/* HSTMATCH module=EBOOT.BIN start=0x001c5974 end=0x001c5ed0 symbol=FUN_001c5974 lang=c++ data=0x002ea608 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Per-frame update of the lobby: the menu, the player's buttons, the voice request, the objects on the stage, and the
   start of the challenge or the event that waits for the talk to end. */
#include "hst/lobby_scene.h"

#define MenuUpdate FUN_001c2498
#define MenuEnter FUN_001cd88c
#define PadBlock FUN_0001ebd4
#define PadUnblock FUN_0001efac
#define PadReset FUN_0001dfe8
#define PadHold FUN_0001e23c
#define IsTalking FUN_001cd2a8
#define IsTargetTalking FUN_001cd354
#define OnlineSelectMode FUN_002ad938
#define IsLeaving FUN_001c821c
#define SelectionConfirm FUN_0021ab48
#define TryTalk FUN_001c85a8
#define VoicePlay FUN_0028c0f8
#define TargetsUpdate FUN_001c8dc8
#define TargetsChoose FUN_001c92ac
#define ScreenUpdate FUN_001cad08
#define CommandsRun FUN_00286f2c
#define RemovedDestroy FUN_001c816c
#define FindChallenge FUN_00193118
#define IsStoryFree FUN_001c7158
#define StringLength FUN_00014a40
#define SetChallengeText FUN_002afb80
#define ModeStart FUN_00225d98
#define StartEvent FUN_001cc7d0
#define PAD DAT_002cfc8c
#define PLAYER DAT_0034a118
#define ONLINE_REQUESTS DAT_0034b590
#define MODE DAT_0034a2e0

enum { MENU_CLOSED = 0, MENU_MAIN = 1, MENU_CHALLENGE = 5, MENU_ONLINE = 7 };
enum { BUTTON_TRIANGLE = 0x1000, BUTTON_CROSS = 0x4000 };
enum { IDLE_FRAMES = 900 };

struct Vec4 {
    float x, y, z, w;
};

struct Pad {
    char pad00[0x80];
    int down;               /* 0x80 */
    char pad84[0x8b - 0x84];
    signed char cancel : 2; /* 0x8b */
    char pad8c[0x90 - 0x8c];
    Vec4 stick;             /* 0x90 */
};

struct Player {
    char pad000[0x34c];
    bool active;            /* 0x34c */
};

struct Mode;

extern "C" {
void MenuUpdate(LobbyMenu *);
void MenuEnter(LobbyMenu *, int state, int time);
void PadBlock();
void PadUnblock();
void PadReset(Pad *, int buttons);
void PadHold(Pad *, int buttons, int on);
int IsTalking(Lobby *);
int IsTargetTalking(Lobby *);
void OnlineSelectMode();
int IsLeaving(Lobby *);
void SelectionConfirm(MenuData *);
int TryTalk(Lobby *);
void VoicePlay(VoiceQueue *, VoiceRequest *, int);
void TargetsUpdate(Lobby *);
void TargetsChoose(Lobby *, bool busy);
void ScreenUpdate(Lobby *);
void CommandsRun(StageObject *);
void RemovedDestroy(Lobby *);
ChallengeRecord *FindChallenge(const char *name);
int IsStoryFree();
unsigned StringLength(const char *);
int SetChallengeText(ScriptText *, ChallengeRecord *);
void ModeStart(Mode *);
void StartEvent(Lobby *, const char *name);
extern Pad *PAD;
extern Player *PLAYER;
extern int ONLINE_REQUESTS;
extern Mode *MODE;
}

inline void OpenMenu(LobbyMenu *menu, int state)
{
    MenuEnter(menu, state, 1);
    MenuUpdate(menu);
}

extern "C" void FUN_001c5974(Lobby *self)
{
    if (PAD->down != 0
        || !(PAD->stick.x == 0.0f && PAD->stick.y == 0.0f && PAD->stick.z == 0.0f && PAD->stick.w == 0.0f)) {
        if (PLAYER != 0)
            PLAYER->active = true;
    }
    bool wasClosed = self->menu->IsState(MENU_CLOSED);
    MenuUpdate(self->menu);
    if (self->menu->IsLocked())
        return;
    bool busy = self->unkf7 || !wasClosed || !self->menu->IsState(MENU_CLOSED) || self->unkf3 || self->challengeWaiting
        || self->eventWaiting || self->unkfe;
    if (busy)
        PadBlock();
    if (self->menu->state == MENU_CLOSED) {
        if (!IsTalking(self) && self->unk114[0] == 0 && !IsTargetTalking(self) && self->idleFrames < 0) {
            OnlineSelectMode();
            if (ONLINE_REQUESTS > 0) {
                LobbyMenu *menu = self->menu;
                menu->unke0 = 0;
                menu->unke4 = false;
                OpenMenu(menu, MENU_ONLINE);
            }
            self->idleFrames = IDLE_FRAMES;
        }
    }
    if (self->menu->state == MENU_CLOSED) {
        if (IsLeaving(self))
            return;
        busy |= self->unkf7;
        if (busy)
            PadBlock();
        if (!IsTalking(self)) {
            if (!self->unkf7 && PAD->cancel == 0) {
                LobbyMenu *menu = self->menu;
                SelectionConfirm(menu->data);
                OpenMenu(menu, MENU_MAIN);
                PadReset(PAD, BUTTON_TRIANGLE);
                PadReset(PAD, BUTTON_CROSS);
                PadHold(PAD, BUTTON_TRIANGLE, 1);
                PadHold(PAD, BUTTON_CROSS, 1);
                busy = true;
                PadBlock();
            } else if (TryTalk(self)) {
                return;
            }
        }
        if (self->menu->unk10 == 0 && self->voice != 0) {
            VoicePlay(self->voices, self->voice, self->voiceArg);
            self->voice = 0;
            self->voiceArg = -1;
        }
        if (self->unkfe && !IsTalking(self))
            self->unkfe = false;
    }
    TargetsUpdate(self);
    TargetsChoose(self, busy);
    ScreenUpdate(self);
    self->spoken.clear();
    for (It<StageObject *> it = self->objects.begin(); it != self->objects.end(); ++it) {
        StageObject *object = *it;
        CommandsRun(object);
        object->Update();
    }
    RemovedDestroy(self);
    if (busy)
        PadUnblock();
    if (self->challengeWaiting && !IsTalking(self) && self->menu->state == MENU_CLOSED && !IsTargetTalking(self)) {
        self->challengeWaiting = false;
        self->target = -1;
        ChallengeRecord *record = FindChallenge(self->nextChallenge);
        if (record == 0)
            return;
        if (IsStoryFree()) {
            if (record->unk2f == 0 && StringLength(record->title) > 1) {
                ChallengeRecord *other = FindChallenge(record->title);
                if (other != 0)
                    record = other;
            }
            if (record->unk2f != 0) {
                LobbyMenu *menu = self->menu;
                if (SetChallengeText(menu->text, record)) {
                    OpenMenu(menu, MENU_CHALLENGE);
                    ModeStart(MODE);
                }
                self->unkf5 = false;
                self->nextChallenge[0] = 0;
            }
        }
    }
    if (self->eventWaiting && !self->challengeWaiting && !IsTalking(self) && self->menu->state == MENU_CLOSED
        && !IsTargetTalking(self)) {
        self->eventWaiting = false;
        StartEvent(self, "event99");
    }
}
