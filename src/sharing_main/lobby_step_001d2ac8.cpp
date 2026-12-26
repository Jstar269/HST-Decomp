/* HSTMATCH module=hstp_trans_main.prx start=0x001d2ac8 end=0x001d33dc symbol=FUN_001d2ac8 lang=c++ rodata=0x002d68e4 helpers=FUN_001d0468@0x001d0468-0x001d0494 */
/* Reconstruction by an AI agent: port of lobby_step_001c4704.cpp from the other module, addresses taken from the disassembly; exact match verified; the empty variadic print function FUN_001d0468 is defined static in front (its known register use decides the registers around the call) and placed by helpers=; names and types await human review. */
/* Per-frame function of the lobby scene: carries out a waiting change to another screen (shop, dressing room, match
   lists) or the return from it, runs the current step of the lobby, and moves and animates the objects. */
#include "hst/lobby_scene.h"

#define ScreenShopInit FUN_002414c8
#define ShopSetMode FUN_00241340
#define DressRoomStart FUN_00248eac
#define ObjectAdd FUN_0001ef34
#define ObjectChildCount FUN_0001f0f0
#define ObjectChild FUN_0001f0f8
#define ObjectShowLayer FUN_0001ef24
#define SoundRelease FUN_001c6d00
#define SoundLoadFirst FUN_001c6c98
#define SoundLoadSecond FUN_001c6ccc
#define MatchListDelete FUN_002bf77c
#define MatchListOpen FUN_002bf5d0
#define MatchListReset FUN_002bf730
#define RulesDelete FUN_0020b8e0
#define RulesOpen FUN_0020b6b0
#define ModeInit FUN_00234e10
#define ModeSet FUN_002352c8
#define ModeMenuData FUN_00234f10
#define ModeUnk20 FUN_00234f1c
#define PlayerModelWait FUN_00094e8c
#define PlayerModelInit FUN_000934c8
#define PlayerModelCopy FUN_000935b4
#define PlayerModelRemovePart FUN_00094a98
#define PlayerModelSetScale FUN_000953a8
#define PlayerModelRefresh FUN_00132274
#define PlayerMoveTo FUN_002985fc
#define PlayerRestart FUN_00132a58
#define PlayerSetMotion FUN_001361c0
#define PlayerSetMode FUN_001354c4
#define SettingsReset FUN_00177ec4
#define LobbyHide FUN_001d8ebc
#define GetProgress FUN_00239ea4
#define ModelsDelete FUN_002b40c8
#define ArchiveLoad FUN_0001c684
#define ArchiveLoadWait FUN_0001c5f4
#define ArchiveClose FUN_0001c73c
#define TargetsReset FUN_001d7be4
#define SlotsRestart FUN_001c26e0
#define IsTalking FUN_001db984
#define StepStart FUN_001d356c
#define StepLoad FUN_001d3574
#define StepUpdate FUN_001d3d40
#define StepRoom FUN_001d4320
#define StepLeave FUN_001d4390
#define StepEnd FUN_001d4578
#define ObjectMove FUN_0029899c
#define ObjectAnimate FUN_002982c0
#define StartEvent FUN_001d8a18
#define StartChallenge FUN_001d7c44
#define DebugPrint FUN_001d0468
#define SHOP DAT_003f398c
#define MODE DAT_003f3610
#define PLAYER DAT_003f3450
#define KEPT_PLAYER DAT_003f468c
#define LAST_SCENE DAT_003f39ac
#define NEXT_SCENE DAT_003f39a8
#define ARCHIVE DAT_003b7ebc
#define UNK_34A264 DAT_003f3594
#define SLOTS DAT_003eaad8
#define PANEL_ARCHIVE DAT_00392138
#define RULE_ARCHIVE DAT_00392158
#define MATCH_ARCHIVE DAT_0039217c
#define SOUND_ARCHIVE_1 DAT_003921a0
#define SOUND_ARCHIVE_2 DAT_003921c8
#define EVENT_END_TEXT DAT_003921f0

enum {
    SCENE_NONE = 89, SCENE_GAME = 2, SCENE_LOBBY = 32, SCENE_SHOP = 33, SCENE_34 = 34, SCENE_DRESS = 35,
    SCENE_MAKER = 36, LAST_FRAME = 0xffff
};
enum { STEP_START = 0, STEP_LOAD = 1, STEP_UPDATE = 2, STEP_ROOM = 3, STEP_LEAVE = 4, STEP_END = 5 };

struct LobbyScreen {
    virtual ~LobbyScreen();
};

struct Mode {
    virtual ~Mode();
};

struct PlayerModel {
    virtual ~PlayerModel();
    char pad04[0xe0 - 4];
};

struct PlayerBody;

struct Player : PlayerModel {
    char body[0x334 - 0xe0]; /* 0xe0 */
    int event;              /* 0x334 */
};

struct Progress {
    char pad0000[0xab4c];
    bool unkab4c;           /* 0xab4c */
};

struct Shop;

extern "C" {
void *ScreenShopInit(void *, int);
void ShopSetMode(Shop *, int);
void DressRoomStart(int);
void ObjectAdd(void *owner, void *object);
int ObjectChildCount(Lobby *);
LobbyScreen *ObjectChild(Lobby *, int index);
void ObjectShowLayer(void *, int layer, int shown);
void SoundRelease(LobbySound *);
void SoundLoadFirst(LobbySound *);
void SoundLoadSecond(LobbySound *);
void MatchListDelete();
void MatchListOpen(ScriptText *, int);
void MatchListReset(int);
void RulesDelete();
void RulesOpen(ScriptText *, int);
void *ModeInit(void *);
void ModeSet(Mode *, int, int);
MenuData *ModeMenuData(Mode *);
int ModeUnk20(Mode *);
void PlayerModelWait(PlayerModel *);
void *PlayerModelInit(void *);
void PlayerModelCopy(PlayerModel *, PlayerModel *);
void PlayerModelRemovePart(PlayerModel *, int part);
void PlayerModelSetScale(float, Player *);
void PlayerModelRefresh(Player *);
void PlayerMoveTo(void *, int, int, int, int, int, int, int);
void PlayerRestart(Player *);
void PlayerSetMotion(Player *, int, int, int, int, int, float);
void PlayerSetMode(Player *, int, int, int);
void SettingsReset();
void LobbyHide(Lobby *);
Progress *GetProgress();
void ModelsDelete();
void ArchiveLoad(void *, int, const char *name);
void ArchiveLoadWait(void *, const char *name);
void ArchiveClose(void *);
void TargetsReset(Lobby *);
void SlotsRestart(void *);
int IsTalking(Lobby *);
void StepStart(Lobby *);
void StepLoad(Lobby *);
void StepUpdate(Lobby *);
void StepRoom(Lobby *);
void StepLeave(Lobby *);
void StepEnd(Lobby *);
void ObjectMove(StageObject *);
void ObjectAnimate(StageObject *);
void StartEvent(Lobby *);
void StartChallenge(Lobby *, bool, int);
static void DebugPrint(...) { }
extern Shop *SHOP;
extern Mode *MODE;
extern Player *PLAYER;
extern PlayerModel *KEPT_PLAYER[];
extern int LAST_SCENE, NEXT_SCENE;
extern char ARCHIVE[], SLOTS[];
extern void *UNK_34A264;
extern const char PANEL_ARCHIVE[], RULE_ARCHIVE[], MATCH_ARCHIVE[], SOUND_ARCHIVE_1[], SOUND_ARCHIVE_2[],
    EVENT_END_TEXT[];
}

void *operator new(unsigned size);

template <class T> inline void SafeDelete(T *&p)
{
    if (p != 0) {
        delete p;
        p = 0;
    }
}

inline void LoadMatchListAndSounds(Lobby *self)
{
    ArchiveLoad(ARCHIVE, 1, MATCH_ARCHIVE);
    MatchListOpen(self->menu->text, 0);
    MatchListReset(1);
    ArchiveClose(ARCHIVE);
    ArchiveLoadWait(ARCHIVE, SOUND_ARCHIVE_1);
    SoundLoadFirst(self->sound);
    ArchiveClose(ARCHIVE);
    ArchiveLoadWait(ARCHIVE, SOUND_ARCHIVE_2);
    SoundLoadSecond(self->sound);
    ArchiveClose(ARCHIVE);
}

inline bool IsDressScene(int scene) { return (unsigned)(scene - SCENE_DRESS) <= SCENE_MAKER - SCENE_DRESS; }

/* The cursor of the lobby stays hidden on the way to and from the dressing room and the character maker. */
inline bool IsCursorShown(int scene)
{
    if (IsDressScene(NEXT_SCENE))
        return 0;
    if (scene == SCENE_LOBBY && IsDressScene(LAST_SCENE))
        return 0;
    return 1;
}

extern "C" void FUN_001d2ac8(Lobby *self)
{
    self->frame++;
    if (self->frame > LAST_FRAME)
        self->frame = 1;
    self->idleFrames--;
    if (self->scene != SCENE_NONE) {
        switch (self->scene) {
        case SCENE_LOBBY:
        case SCENE_GAME:
            SafeDelete(self->screen);
            break;
        case SCENE_SHOP: {
            SafeDelete(self->screen);
            void *mem = operator new(60);
            if (mem != 0)
                mem = ScreenShopInit(mem, 1);
            self->screen = (LobbyScreen *)mem;
            ObjectAdd(self, self->screen);
            ShopSetMode(SHOP, 1);
            break;
        }
        case SCENE_34:
            SafeDelete(self->screen);
            break;
        case SCENE_DRESS:
            SafeDelete(self->screen);
            DressRoomStart(0);
            self->screen = ObjectChild(self, ObjectChildCount(self) - 1);
            SoundRelease(self->sound);
            MatchListDelete();
            break;
        case SCENE_MAKER: {
            SafeDelete(self->screen);
            ModeSet(MODE, 0, 0);
            for (It<StageObject *> it = self->objects.begin(); it != self->objects.end(); ++it)
                (*it)->unk60 = 0;
            SoundRelease(self->sound);
            MatchListDelete();
            RulesDelete();
            LobbyMenu *menu = self->menu;
            menu->unk54 = 0;
            menu->unk20 = 0;
            menu->data = 0;
            delete MODE;
            PlayerModelWait(PLAYER);
            void *mem = operator new(sizeof(PlayerModel));
            if (mem != 0)
                mem = PlayerModelInit(mem);
            KEPT_PLAYER[0] = (PlayerModel *)mem;
            PlayerModelCopy(KEPT_PLAYER[0], PLAYER);
            SettingsReset();
            self->screen = ObjectChild(self, ObjectChildCount(self) - 1);
            LobbyHide(self);
            break;
        }
        }
        if (LAST_SCENE == SCENE_MAKER) {
            GetProgress()->unkab4c = false;
            ModelsDelete();
            ArchiveLoad(ARCHIVE, 1, PANEL_ARCHIVE);
            void *mem = operator new(64);
            if (mem != 0)
                ModeInit(mem);
            ObjectAdd(self, MODE);
            LobbyMenu *menu = self->menu;
            menu->data = ModeMenuData(MODE);
            menu->unk20 = ModeUnk20(MODE);
            menu->unk54 = UNK_34A264;
            ArchiveClose(ARCHIVE);
            if (KEPT_PLAYER[0] != 0) {
                PlayerModelWait(KEPT_PLAYER[0]);
                PlayerModelRemovePart(KEPT_PLAYER[0], 5);
                PlayerModelCopy(PLAYER, KEPT_PLAYER[0]);
                PlayerModelSetScale(1.0f, PLAYER);
                PlayerModelRefresh(PLAYER);
            } else {
                PlayerMoveTo(PLAYER->body, 0, 0, 0, 0, 0, 0, 0);
            }
            PlayerRestart(PLAYER);
            SafeDelete(KEPT_PLAYER[0]);
            PlayerSetMotion(PLAYER, -1, 0, 0, 1, 1, -1.0f);
            PlayerSetMode(PLAYER, 0, -1, 1);
            ArchiveLoad(ARCHIVE, 1, RULE_ARCHIVE);
            RulesOpen(self->menu->text, 0);
            ArchiveClose(ARCHIVE);
            LoadMatchListAndSounds(self);
            TargetsReset(self);
        } else if (LAST_SCENE == SCENE_DRESS) {
            LoadMatchListAndSounds(self);
        }
        switch (self->scene) {
        case SCENE_LOBBY:
        case SCENE_GAME:
            SlotsRestart(SLOTS);
            break;
        }
        self->scene = SCENE_NONE;
    }
    if (self->screen == 0) {
        unsigned char talking = IsTalking(self);
        bool left = false;
        switch (self->step) {
        case STEP_START:
            StepStart(self);
            break;
        case STEP_LOAD:
            StepLoad(self);
            break;
        case STEP_UPDATE:
            StepUpdate(self);
            break;
        case STEP_ROOM:
            StepRoom(self);
            left = true;
            break;
        case STEP_LEAVE:
            StepLeave(self);
            left = true;
            break;
        case STEP_END:
            StepEnd(self);
            break;
        }
        if (left)
            return;
        if (!IsTalking(self)) {
            for (It<StageObject *> it = self->objects.begin(); it != self->objects.end(); ++it)
                ObjectMove(*it);
        }
        if (self->step != STEP_LOAD || self->frame <= 1) {
            for (It<StageObject *> it = self->objects.begin(); it != self->objects.end(); ++it)
                ObjectAnimate(*it);
        }
        if (self->unkfe && self->playerKept == 0)
            StartEvent(self);
        if (self->unkf9 && !self->unkfe)
            StartChallenge(self, self->unkfb, self->unk100);
        if (self->unke1) {
            SlotsRestart(SLOTS);
            self->unke1 = false;
        }
        if (talking && !IsTalking(self)) {
            PLAYER->event = -1;
            DebugPrint(EVENT_END_TEXT);
        }
    }
    if (self->cursor != 0) {
        int shown = !self->screen;
        if (!shown)
            shown = IsCursorShown(self->scene);
        ObjectShowLayer(self->cursor, 0, shown);
        ObjectShowLayer(self->cursor, 1, shown);
    }
}
