/* HSTMATCH module=EBOOT.BIN start=0x001c51dc end=0x001c596c symbol=FUN_001c51dc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* First step of the lobby: the first call loads every archive of the lobby, creates the menus and effects, enters the
   first room and opens the result prompt after a match. Later calls wait for the button or the time limit of that
   prompt and then start the lobby itself. */
#include "hst/lobby_scene.h"

#define SectionBegin FUN_00000020
#define SectionEnd FUN_00000028
#define SlotsStart FUN_001b492c
#define SlotsStop FUN_001b4104
#define SlotsStopVoice FUN_001b4958
#define SlotsFade FUN_001b40d8
#define SlotsPlay FUN_001b1c44
#define MovieFade FUN_002932b8
#define PromptUpdate FUN_0015a118
#define PromptInit FUN_00159f08
#define PromptOpen FUN_0015b6a4
#define LayerShow FUN_0001f63c
#define Random FUN_0001342c
#define SetRoomFlag FUN_0022c1ac
#define ArchiveLoadWait FUN_0001ca58
#define ArchiveLoad FUN_0001cad0
#define ArchiveClose FUN_0001cb88
#define ArchiveSetBuffer FUN_0001bfb4
#define ArchiveBuffer FUN_0001cbfc
#define ArchiveBufferSize FUN_0001cc54
#define MemoryAlign FUN_00010184
#define MemoryFree FUN_000104e0
#define ObjectAdd FUN_0001f21c
#define SaveMenuInit FUN_0018ff74
#define EffectsReset FUN_0012d454
#define LayoutInit FUN_00102e38
#define LayoutLoad FUN_00104118
#define ModeInit FUN_0022589c
#define ModeMenuData FUN_0022599c
#define ModeUnk20 FUN_002259a8
#define ModelInit FUN_00056b98
#define ModelLoadMotion FUN_000573a0
#define ModelSetMatrix FUN_00055044
#define MessagesInit FUN_001108fc
#define ChallengesLoad FUN_00194030
#define ItemNamesLoad FUN_00064bf4
#define ItemTablesLoad FUN_0028af58
#define EffectPoolInit FUN_0027d17c
#define Object27cc30Init FUN_0027cc30
#define RoomEnter FUN_001c725c
#define RemovedDestroy FUN_001c816c
#define ScreenUpdate FUN_001cad08
#define HasWaitingEvent FUN_001c8ccc
#define PadBlock FUN_0001ebd4
#define PadUnblock FUN_0001efac
#define CommandsRun FUN_00286f2c
#define CameraReset FUN_0012f3f0
#define TargetsReset FUN_001c9750
#define GetResultMessage FUN_0015b698
#define GetMessageKind FUN_0015cbc4
#define SceneFade FUN_000478d4
#define SLOTS DAT_0034179c
#define PAD DAT_002cfc8c
#define MOVIE DAT_0034a820
#define RENDERER DAT_00331b84
#define MODE DAT_0034a2e0
#define RANDOM_SEED DAT_0034a10c
#define ARCHIVE DAT_0030ebf4
#define ARCHIVE_MEMORY DAT_0030ab9c
#define UNK_34A264 DAT_0034a264
#define UNIT_MATRIX DAT_002bc410
#define CAMERA_WORDS DAT_0033b580
#define LAST_SCENE DAT_0034a67c
#define SECTION_NAME DAT_002ea4f0
#define LOBBY_ARCHIVE DAT_002ea4f8
#define ITEM_ARCHIVE DAT_002ea518
#define ITEM_LAYOUT DAT_002ea368
#define PANEL_ARCHIVE DAT_002ea424
#define MATCH_ARCHIVE DAT_002ea53c
#define LOADING_MODEL DAT_002ea30c
#define LOADING_MOTION DAT_002ea33c
#define OTHERS_ARCHIVE DAT_002ea55c
#define LOBBY_TABLE DAT_002ea57c
#define TABLE_SEPARATORS DAT_002ea594
#define ITEM_TABLE DAT_002ea598
#define POINT_TABLE DAT_002ea5c4
#define EFFECT_TABLE DAT_002ea5f0

enum {
    ARCHIVE_ALIGN = 64, ARCHIVE_SIZE = 0x100000, LOAD_FRAME = 1, FIRST_WAIT_FRAME = 2, SKIP_FRAMES = 300, LAST_WAIT_FRAME = 3000,
    STEP_RUN = 2, LAYER_COUNT = 3, SOUND_START = 3, SOUND_RESULT = 14, SCENE_MATCH = 76, MESSAGE_RESULT = 11
};

struct Matrix;
struct Movie;
struct Mode;
struct CameraWords;

struct Pad {
    char pad00[0x8b];
    signed char unk8b : 2;
    signed char decide : 2; /* 0x8b */
};

struct Renderer {
    char pad00[0x50];
    bool unk50, unk51;      /* 0x50 */
};

struct Prompt {
    virtual ~Prompt();
    char pad04[0x1c - 4];
    bool visible;           /* 0x1c */
};

struct Layout {
    virtual ~Layout();
};

struct Model {
    virtual void unk0();
    virtual void unk1();
    virtual void Load(const char *name, const char *folder, int, int, int, int);
};

struct LobbyCursor {
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void Load();
};

extern "C" {
void SectionBegin(const char *name);
void SectionEnd();
void SlotsStart(void *);
void SlotsStop(void *);
void SlotsStopVoice(void *);
void SlotsFade(void *);
int SlotsPlay(void *, int);
void MovieFade(float, Movie *, int);
void PromptUpdate(Prompt *);
void *PromptInit(void *, int);
void PromptOpen(Prompt *, int message, int, int);
void LayerShow(void *, int layer, int shown);
int Random();
void SetRoomFlag(int room);
void ArchiveLoadWait(void *, const char *name);
void ArchiveLoad(void *, int, const char *name);
void ArchiveClose(void *);
void ArchiveSetBuffer(void *, void *buffer, int size);
void *ArchiveBuffer();
int ArchiveBufferSize();
void *MemoryAlign(int align, int size);
void MemoryFree(void *);
void ObjectAdd(void *owner, void *object);
void *SaveMenuInit(void *);
void EffectsReset();
void *LayoutInit(void *);
void LayoutLoad(Layout *, const char *name, int);
void *ModeInit(void *);
MenuData *ModeMenuData(Mode *);
int ModeUnk20(Mode *);
void *ModelInit(void *);
void ModelLoadMotion(Model *, int, const char *name, int, int);
void ModelSetMatrix(Model *, const Matrix &);
void *MessagesInit(void *);
void ChallengesLoad(int);
bool ItemNamesLoad(ItemNames *, const char *name, int, const char *separators);
void ItemTablesLoad(VoiceQueue *, const char *items, const char *points, const char *effects);
void *EffectPoolInit(void *);
void *Object27cc30Init(void *);
void RoomEnter(Lobby *, int area, int room);
void RemovedDestroy(Lobby *);
void ScreenUpdate(Lobby *);
int HasWaitingEvent(Lobby *);
void PadBlock();
void PadUnblock();
void CommandsRun(StageObject *);
void CameraReset(CameraWords *);
void TargetsReset(Lobby *);
int GetResultMessage();
void GetMessageKind(int message, int *kind, int *index);
void SceneFade(int, int);
extern char SLOTS[], ARCHIVE[], ARCHIVE_MEMORY[];
extern Pad *PAD;
extern Movie *MOVIE;
extern Renderer *RENDERER;
extern Mode *MODE;
extern int RANDOM_SEED;
extern void *UNK_34A264;
extern const Matrix UNIT_MATRIX;
extern CameraWords *CAMERA_WORDS;
extern int LAST_SCENE;
extern const char SECTION_NAME[], LOBBY_ARCHIVE[], ITEM_ARCHIVE[], ITEM_LAYOUT[], PANEL_ARCHIVE[], MATCH_ARCHIVE[],
    LOADING_MODEL[], LOADING_MOTION[], OTHERS_ARCHIVE[], LOBBY_TABLE[], TABLE_SEPARATORS[], ITEM_TABLE[],
    POINT_TABLE[], EFFECT_TABLE[];
}

void *operator new(unsigned size);

inline void SetStep(Lobby *self, int step)
{
    self->step = step;
    self->frame = 0;
}

inline void ShowStage(Lobby *self, bool shown)
{
    if (MODE != 0) {
        LayerShow(MODE, 0, shown);
        LayerShow(MODE, 1, shown);
        LayerShow(MODE, 2, shown);
    }
    LayerShow(self->effects, 0, shown);
    LayerShow(self->effects, 1, shown);
    LayerShow(self->effects, 2, shown);
}

inline void SetRendererFlags(bool on)
{
    Renderer *renderer = RENDERER;
    renderer->unk50 = on;
    renderer->unk51 = on;
}

extern "C" void FUN_001c51dc(Lobby *self)
{
    SectionBegin(SECTION_NAME);
    if (self->frame > LOAD_FRAME) {
        if (self->frame == FIRST_WAIT_FRAME)
            SlotsStart(SLOTS);
        if (PAD->decide == 0 || self->frame >= SKIP_FRAMES) {
            if (self->frame < LAST_WAIT_FRAME) {
                self->frame = LAST_WAIT_FRAME;
                if (MOVIE != 0) {
                    MovieFade(65535.0f, MOVIE, 5);
                    return;
                }
            }
        }
        if (self->menu->prompt != 0)
            PromptUpdate(self->menu->prompt);
        if (self->frame > LAST_WAIT_FRAME) {
            SetStep(self, STEP_RUN);
            LobbyMenu *menu = self->menu;
            if (menu->prompt != 0) {
                delete menu->prompt;
                menu->prompt = 0;
            }
            SlotsPlay(SLOTS, SOUND_START);
            SlotsStop(SLOTS);
            SlotsStopVoice(SLOTS);
            SetRendererFlags(false);
            ShowStage(self, true);
        }
        return;
    }
    RANDOM_SEED = Random();
    SetRoomFlag(self->unkcc);
    self->unkfa = false;
    self->spoken.clear();
    ArchiveLoadWait(ARCHIVE, LOBBY_ARCHIVE);
    void *mem = operator new(64);
    if (mem != 0)
        mem = SaveMenuInit(mem);
    ObjectAdd(self, mem);
    EffectsReset();
    ArchiveClose(ARCHIVE);

    void *buffer = MemoryAlign(ARCHIVE_ALIGN, ARCHIVE_SIZE);
    ArchiveSetBuffer(ARCHIVE_MEMORY, buffer, ARCHIVE_SIZE);
    ArchiveLoadWait(ARCHIVE, ITEM_ARCHIVE);
    LobbyMenu *menu = self->menu;
    if (menu->itemLayout != 0) {
        delete menu->itemLayout;
        menu->itemLayout = 0;
    }
    mem = operator new(84);
    if (mem != 0)
        mem = LayoutInit(mem);
    menu->itemLayout = (Layout *)mem;
    LayoutLoad(menu->itemLayout, ITEM_LAYOUT, 0);
    ArchiveClose(ARCHIVE);
    void *memory = ArchiveBuffer();
    ArchiveSetBuffer(ARCHIVE_MEMORY, memory, ArchiveBufferSize());
    MemoryFree(buffer);

    ArchiveLoad(ARCHIVE, 1, PANEL_ARCHIVE);
    mem = operator new(64);
    if (mem != 0)
        ModeInit(mem);
    ObjectAdd(self, MODE);
    menu = self->menu;
    menu->data = ModeMenuData(MODE);
    menu->unk20 = ModeUnk20(MODE);
    menu->unk54 = UNK_34A264;
    ArchiveClose(ARCHIVE);

    ArchiveLoad(ARCHIVE, 1, MATCH_ARCHIVE);
    menu = self->menu;
    mem = operator new(432);
    if (mem != 0)
        mem = ModelInit(mem);
    menu->loading = (Model *)mem;
    menu->loading->Load(LOADING_MODEL, 0, 0, 0, 0, 0);
    ModelLoadMotion(menu->loading, 0, LOADING_MOTION, 0, 0);
    ModelSetMatrix(menu->loading, UNIT_MATRIX);
    mem = operator new(124);
    if (mem != 0)
        mem = MessagesInit(mem);
    menu->messages = mem;
    ChallengesLoad(0);
    ArchiveClose(ARCHIVE);

    ArchiveLoadWait(ARCHIVE, OTHERS_ARCHIVE);
    self->cursor->Load();
    ItemNamesLoad(self->itemNames, LOBBY_TABLE, 1, TABLE_SEPARATORS);
    ItemTablesLoad(self->voices, ITEM_TABLE, POINT_TABLE, EFFECT_TABLE);
    ArchiveClose(ARCHIVE);

    mem = operator new(72);
    if (mem != 0)
        mem = EffectPoolInit(mem);
    self->effects = (EffectPool *)mem;
    ObjectAdd(self, self->effects);
    mem = operator new(76);
    if (mem != 0)
        mem = Object27cc30Init(mem);
    self->unk174 = mem;
    ObjectAdd(self, self->unk174);
    int area = self->unkcc;
    int room = self->unkd0;
    self->unkcc = -1;
    self->unkd0 = -1;
    RoomEnter(self, area, room);
    self->unkf8 = false;
    RemovedDestroy(self);
    ScreenUpdate(self);
    if (!self->eventWaiting && HasWaitingEvent(self))
        self->eventWaiting = true;
    PadBlock();
    self->spoken.clear();
    for (It<StageObject *> it = self->objects.begin(); it != self->objects.end(); ++it) {
        StageObject *object = *it;
        CommandsRun(object);
        object->Update();
        object->Place();
    }
    RemovedDestroy(self);
    PadUnblock();
    if (CAMERA_WORDS != 0)
        CameraReset(CAMERA_WORDS);
    TargetsReset(self);
    int kind, index;
    GetMessageKind(GetResultMessage(), &kind, &index);
    if (kind == MESSAGE_RESULT && LAST_SCENE == SCENE_MATCH) {
        SlotsFade(SLOTS);
        SetRendererFlags(true);
        ShowStage(self, false);
        menu = self->menu;
        mem = operator new(1136);
        if (mem != 0)
            mem = PromptInit(mem, 0);
        menu->prompt = (Prompt *)mem;
        int message = GetResultMessage();
        PromptOpen(menu->prompt, message, 0, 1);
        menu->prompt->visible = true;
        SlotsPlay(SLOTS, SOUND_RESULT);
    } else {
        SetStep(self, STEP_RUN);
        SceneFade(STEP_RUN, 1);
    }
    SectionEnd();
}
