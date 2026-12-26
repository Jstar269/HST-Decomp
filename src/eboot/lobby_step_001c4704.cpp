/* HSTMATCH module=EBOOT.BIN start=0x001c4704 end=0x001c5018 symbol=FUN_001c4704 lang=c++ rodata=0x002c63d4 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Per-frame function of the lobby scene: carries out a waiting change to another screen (shop, dressing room, match
   lists) or the return from it, runs the current step of the lobby, and moves and animates the objects. */
#include "hst/lobby_scene.h"

#define ScreenShopInit FUN_002313c8
#define ShopSetMode FUN_00231240
#define DressRoomStart FUN_00238d74
#define ObjectAdd FUN_0001f21c
#define ObjectChildCount FUN_0001f2f8
#define ObjectChild FUN_0001f300
#define ObjectShowLayer FUN_0001f20c
#define SoundRelease FUN_001b9014
#define SoundLoadFirst FUN_001b8fac
#define SoundLoadSecond FUN_001b8fe0
#define MatchListDelete FUN_002afd2c
#define MatchListOpen FUN_002afb80
#define MatchListReset FUN_002afce0
#define RulesDelete FUN_001fd110
#define RulesOpen FUN_001fcf64
#define ModeInit FUN_0022589c
#define ModeSet FUN_00225d54
#define ModeMenuData FUN_0022599c
#define ModeUnk20 FUN_002259a8
#define PlayerModelWait FUN_00092ff8
#define PlayerModelInit FUN_00091830
#define PlayerModelCopy FUN_0009191c
#define PlayerModelRemovePart FUN_00092c38
#define PlayerModelSetScale FUN_00093484
#define PlayerModelRefresh FUN_00127004
#define PlayerMoveTo FUN_00286f00
#define PlayerRestart FUN_001277e8
#define PlayerSetMotion FUN_0012ad54
#define PlayerSetMode FUN_0012a254
#define SettingsReset FUN_0016bc9c
#define LobbyHide FUN_001ca8e8
#define GetProgress FUN_0022a930
#define ModelsDelete FUN_002a4938
#define ArchiveLoad FUN_0001cad0
#define ArchiveLoadWait FUN_0001ca58
#define ArchiveClose FUN_0001cb88
#define TargetsReset FUN_001c9750
#define SlotsRestart FUN_001b46bc
#define IsTalking FUN_001cd2a8
#define StepStart FUN_001c51d4
#define StepLoad FUN_001c51dc
#define StepUpdate FUN_001c5974
#define StepRoom FUN_001c5f54
#define StepLeave FUN_001c5fc4
#define StepEnd FUN_001c6180
#define ObjectMove FUN_002872a0
#define ObjectAnimate FUN_00286bc4
#define StartEvent FUN_001ca4a8
#define StartChallenge FUN_001c97b0
#define DebugPrint FUN_001c5018
#define SHOP DAT_0034a65c
#define MODE DAT_0034a2e0
#define PLAYER DAT_0034a118
#define KEPT_PLAYER DAT_0034b340
#define LAST_SCENE DAT_0034a67c
#define NEXT_SCENE DAT_0034a678
#define ARCHIVE DAT_0030ebf4
#define UNK_34A264 DAT_0034a264
#define SLOTS DAT_0034179c
#define PANEL_ARCHIVE DAT_002ea424
#define RULE_ARCHIVE DAT_002ea444
#define MATCH_ARCHIVE DAT_002ea468
#define SOUND_ARCHIVE_1 DAT_002ea48c
#define SOUND_ARCHIVE_2 DAT_002ea4b4
#define EVENT_END_TEXT DAT_002ea4dc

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
void DebugPrint(const char *format, ...);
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

extern "C" void FUN_001c4704(Lobby *self)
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
