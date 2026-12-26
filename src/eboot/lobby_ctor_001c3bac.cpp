/* HSTMATCH module=EBOOT.BIN start=0x001c3bac end=0x001c4170 symbol=FUN_001c3bac lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the lobby: creates the menu, the sounds and the item names, clears the match profile, stores the last
   chosen speed in the save and puts every list and counter to its start value. */
#include "hst/lobby_scene.h"

#define LOBBY_VTABLE DAT_00309320
#define ObjectInit FUN_0001f06c
#define ObjectAdd FUN_0001f21c
#define EventTableInit FUN_00155ea4
#define LobbyMenuInit FUN_001c2250
#define ItemNamesInit FUN_000649c0
#define VoiceQueueInit FUN_0028ae30
#define ItemsReset FUN_00289cd4
#define ModelsDelete FUN_002a4938
#define MemorySet FUN_000114c0
#define GetProgress FUN_0022a930
#define IsSaveUsed FUN_0022c0d4
#define TexturesResize FUN_00042698
#define PointersReserve FUN_001ce64c
#define PointersFill FUN_001ce598
#define BuffersFill FUN_001ce7b0
#define LobbySetStep FUN_001c51c8
#define LobbySoundInit FUN_001b8d38
#define LobbyCursorInit FUN_002636d8
#define PROFILE DAT_00341d10
#define SAVE DAT_003415a8
#define SPEED_MIN DAT_002ea2cc
#define SPEED_MAX DAT_002ea2d0
#define TEXTURES DAT_00310fc4
#define LOBBY DAT_0034a114
#define ROOT_OBJECT DAT_0030fe20
#define UNIT_MATRIX DAT_002bc410
#define FIRST_ROOM DAT_002ea420
#define FIRST_DOOR DAT_0034a110

struct Matrix {
    LobbyVec4 row0, row1, row2, row3;
};

struct Profile {
    ChallengeRecord record; /* 0x00 */
    bool unk6c;             /* 0x6c */
};

struct Progress {
    char pad0000[0xab20];
    int room;               /* 0xab20 */
    int door;               /* 0xab24 */
    char padab28[0xab40 - 0xab28];
    int speed;              /* 0xab40 */
};

struct SaveOptions {
    char pad0000[0x1034];
    short speed;            /* 0x1034 */
};

struct Save {
    char pad00[0x80];
    SaveOptions options;    /* 0x80 */
};

struct Textures;

extern "C" {
void ObjectInit(Lobby *);
void ObjectAdd(void *owner, void *object);
EventTable *EventTableInit(void *);
LobbyMenu *LobbyMenuInit(void *, Lobby *);
ItemNames *ItemNamesInit(void *);
VoiceQueue *VoiceQueueInit(void *);
void ItemsReset(int *);
void ModelsDelete();
void *MemorySet(void *, int value, unsigned size);
Progress *GetProgress();
bool IsSaveUsed();
void TexturesResize(Textures *, int width, int height);
void PointersReserve(void *vector, unsigned n);
void PointersFill(void *vector, unsigned n, void *const &x, ListTag);
void BuffersFill(void *vector, unsigned n, void *const &x, ListTag);
void LobbySetStep(Lobby *, int step);
LobbySound *LobbySoundInit(void *);
LobbyCursor *LobbyCursorInit(void *);
extern void *LOBBY_VTABLE;
extern Profile PROFILE;
extern Save *SAVE;
extern int SPEED_MIN, SPEED_MAX;
extern Textures *TEXTURES;
extern Lobby *LOBBY;
extern char ROOT_OBJECT[];
extern Matrix UNIT_MATRIX;
extern int FIRST_ROOM, FIRST_DOOR;
}

void *operator new(unsigned size);

template <class V> inline void Init(V &v)
{
    v.data = 0;
    v.size = 0;
    v.capacity = 0;
}

template <class V> inline void Reserve(V &v, unsigned n)
{
    if (v.capacity < n)
        PointersReserve(&v, n);
}

template <class V> inline void Resize(V &v, unsigned n, void *const &x)
{
    if (v.size < n)
        PointersFill(&v, n - v.size, x, ListTag());
    else if (n < v.size)
        v.shrink(v.size - n, ListTag());
}

inline void ResizeBuffers(Vector<void *> &v, unsigned n, void *const &x)
{
    if (v.size < n)
        BuffersFill(&v, n - v.size, x, ListTag());
    else if (n < v.size)
        v.shrink(v.size - n, ListTag());
}

inline void Copy(LobbyVec4 &to, const LobbyVec4 &from)
{
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
    to.w = from.w;
}

inline int Clamp(const unsigned short &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

extern "C" Lobby *FUN_001c3bac(Lobby *self)
{
    ObjectInit(self);
    self->vtable = &LOBBY_VTABLE;
    void *mem = operator new(4);
    if (mem != 0)
        mem = EventTableInit(mem);
    self->events = (EventTable *)mem;
    Init(self->objects);
    Init(self->talkers);
    Init(self->spoken);
    Init(self->buffers);
    Init(self->unk70);
    Init(self->unk7c);
    Init(self->unk88);
    self->unk94 = 0;
    self->playerKept = 0;
    self->voice = 0;
    mem = operator new(272);
    if (mem != 0)
        mem = LobbyMenuInit(mem, self);
    self->menu = (LobbyMenu *)mem;
    self->sound = 0;
    self->cursor = 0;
    self->screen = 0;
    self->effects = 0;
    mem = operator new(16);
    if (mem != 0)
        mem = ItemNamesInit(mem);
    self->itemNames = (ItemNames *)mem;
    mem = operator new(40);
    if (mem != 0)
        mem = VoiceQueueInit(mem);
    self->voices = (VoiceQueue *)mem;
    ItemsReset(self->items);
    ModelsDelete();
    MemorySet(&PROFILE, 0, sizeof(ChallengeRecord));
    PROFILE.record.unk68 = -1;
    PROFILE.record.unk6a = -1;
    PROFILE.record.unk24 = -1;
    PROFILE.unk6c = false;
    if (GetProgress()->speed >= 0) {
        if (IsSaveUsed()) {
            Progress *progress = GetProgress();
            SaveOptions &options = SAVE->options;
            options.speed = Clamp((unsigned short)progress->speed, SPEED_MIN, SPEED_MAX);
        }
        Progress *progress = GetProgress();
        progress->speed = -1;
    }
    TexturesResize(TEXTURES, 512, 512);
    LOBBY = self;
    ObjectAdd(ROOT_OBJECT, self);
    self->objects.clear();
    Reserve(self->objects, 128);
    self->spoken.clear();
    Reserve(self->spoken, 32);
    Resize(self->talkers, 40, 0);
    ResizeBuffers(self->buffers, 40, 0);
    Resize(self->unk7c, 64, 0);
    self->unk70.clear();
    Reserve(self->unk70, 32);
    self->unk88.clear();
    Reserve(self->unk88, 32);
    Copy(self->unka0, UNIT_MATRIX.row3);
    Copy(self->unkb0, UNIT_MATRIX.row3);
    self->unkc0 = -1;
    self->step = 1;
    self->frame = 0;
    self->unkcc = FIRST_ROOM;
    self->unkd0 = FIRST_DOOR;
    self->unkd4 = -1;
    self->unkd8 = -1;
    self->unkdc = -1;
    self->unke0 = false;
    self->unke1 = false;
    self->unke2 = false;
    self->next = -1;
    self->target = -1;
    self->unkec = -1;
    if (GetProgress()->room >= 0) {
        LobbySetStep(self, 1);
        self->unkcc = GetProgress()->room;
        self->unkd0 = GetProgress()->door;
    }
    self->unkf0 = false;
    self->unkf1 = false;
    self->unkf2 = false;
    self->unkf3 = false;
    self->challengeWaiting = false;
    self->unkf5 = false;
    self->eventWaiting = false;
    self->unkf7 = false;
    self->unkf8 = false;
    self->unkf9 = false;
    self->unkfa = false;
    self->unkfb = false;
    self->unkfc = false;
    self->longMatch = false;
    self->unkfe = false;
    self->unk100 = -1;
    MemorySet(self->challenge, 0, sizeof(self->challenge));
    MemorySet(self->unk114, 0, sizeof(self->unk114));
    MemorySet(self->nextChallenge, 0, sizeof(self->nextChallenge));
    unsigned i = 0;
    do {
        self->unk134[i] = -1;
    } while (++i < 6);
    self->voiceArg = -1;
    self->idleFrames = 5;
    self->unk158 = 0;
    mem = operator new(76);
    if (mem != 0)
        mem = LobbySoundInit(mem);
    self->sound = (LobbySound *)mem;
    ObjectAdd(self, self->sound);
    mem = operator new(76);
    if (mem != 0)
        mem = LobbyCursorInit(mem);
    self->cursor = (LobbyCursor *)mem;
    ObjectAdd(self, self->cursor);
    self->scene = 89;
    self->unk18c = true;
    self->unk18d = true;
    self->unk18e = true;
    return self;
}
