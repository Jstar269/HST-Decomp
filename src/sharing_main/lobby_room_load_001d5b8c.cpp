/* HSTMATCH module=hstp_trans_main.prx start=0x001d5b8c end=0x001d6148 symbol=FUN_001d5b8c lang=c++ data=0x00392494 */
/* Reconstruction by an AI agent: port of lobby_room_load_001c772c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. Corrected by an AI agent (Claude Code, claude-opus-5-6): the flag test gets its argument, which had been missing. */
/* Loads one lobby room: with a new area its texts, sounds and items first, then the room's motions, scene and script,
   and puts the player's avatar and the room's music in place. */
enum Area { AREA_GARDEN = 7 };
enum {
    ARENA_TEMP = 64, ROOMS = 6, ROOM_GARDEN_LAST = 3, BGM_NONE = -1, SOUND_BUFFER = 0x1ccccc,
    ROOM_BUFFER = 0x100000
};

struct Script;
extern "C" void FUN_00298064(Script *script, const char *path);
extern "C" void FUN_002985fc(Script *script, int, int, int, int area, int room, int, int);
extern "C" void FUN_0029a8ac(Script *script);

struct Script {
    char data[0x40];

    void Stop() { FUN_0029a8ac(this); }
    void Load(const char *path) { FUN_00298064(this, path); }
    void Reset(int area, int room) { FUN_002985fc(this, 0, 0, 0, area, room, 0, 0); }
};

struct Object {
    char data[0x1320];
};

struct Scene : Object, Script {
    char pad1360[0x13d0 - 0x1360];
};

struct AvatarBase {
    char data[0xe0];
};

struct Avatar : AvatarBase, Script {
    char pad120[0x420 - 0x120];
};

extern "C" void FUN_000104e0(void *memory);
void operator delete(void *memory);
void *operator new(unsigned size);

struct TextBank {
    bool loaded;            /* 0x00 */
    void *data;             /* 0x04 */
    int unk08[2];

    TextBank() : loaded(false), data(0) {}
    ~TextBank()
    {
        if (loaded) {
            if (data != 0)
                FUN_000104e0(data);
        }
    }
};

struct TextSet {
    char data[0x40];
};

struct TextGroup {
    char pad00[0x24];
    TextBank *bank;         /* 0x24 */
    char pad28[0x34 - 0x28];
    TextSet texts;          /* 0x34 */
};

struct Room {
    char pad000[0x15c];
    TextGroup *group;       /* 0x15c */
    void *sound;            /* 0x160 */
    char pad164[0x170 - 0x164];
    void *cameraScript;     /* 0x170 */
    int unk174;
    void *itemNames;        /* 0x178 */
    void *doors;            /* 0x17c */
    char items[4];          /* 0x180 */
};

extern "C" {
extern Scene *DAT_003e48b4;
extern Avatar *DAT_003f3450;
extern const char DAT_00391f58[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00392604[];   /* "g_pAvatarPC == 0" */
extern const char DAT_00391fac[];   /* "lobby_script_manager.cpp" */
void FUN_001d0468(...);
extern void *DAT_003f3610;
extern char DAT_003b3e6c[];
extern char DAT_003b7ebc[];
extern const char DAT_00392094[];   /* "data/script/text_bin/to/lobby_text%02d.to" */
extern const char DAT_003920c0[];   /* "data/script/text_bin/label/lobby_text%02d.lbl" */
extern const char DAT_003920f0[];   /* "data/script/text_bin/motion/lobby_text%02d_motion.tmo" */
extern const int DAT_00392514[][ROOMS]; /* music of each room */
extern const char DAT_00392618[];   /* "lobby/020_lobby/%02d_010_text.xb" */
extern const char DAT_0039263c[];   /* "lobby/020_lobby/%02d_020_sound.xb" */
extern const char DAT_00392660[];   /* "lobby/020_lobby/%02d_030_item.xb" */
extern const char DAT_00392684[];   /* "data/lobby/%s" */
extern const char DAT_00392694[];   /* "lobby/030_room/%02d_%02d_005_motion.xb" */
extern const char DAT_003926bc[];   /* "lobby/030_room/%02d_%02d_010_lobby.xb" */
extern const char DAT_003926e4[];   /* "lobby/030_room/%02d_%02d_020_script_01.xb" */
extern const char DAT_00392710[];   /* "data/script/script_bin/lobby%02d/room%02d.esd" */
void *FUN_00010184(int arena, int size);
void FUN_000143b0(char *text, const char *format, ...);
void FUN_0001bb2c(char *loader, void *buffer, int size);
void FUN_0001c5f4(char *archive, const char *format, ...);
void FUN_0001c684(char *archive, int wait, const char *format, ...);
void FUN_0001c73c(char *archive);
void *FUN_0001c848(void);
int FUN_0001c8a0(void);
const char *FUN_000661a8(void *names, int area, int column);
void FUN_00110be0(TextBank *bank, const char *path);
Avatar *FUN_00131b48(Avatar *avatar);
void FUN_00132a58(Avatar *avatar);
void FUN_001354c4(Avatar *avatar, int mode, int sub, int force);
Scene *FUN_001380b8(Scene *scene);
void FUN_00138964(Scene *scene, int area, int room);
void FUN_001c6c2c(void *sound, int area, int);
void FUN_001c6c80(void *sound, int music);
void FUN_001d4be0(Room *self, Script *script);
int FUN_001d6148(Room *self, int area, int room, int indexed);
void FUN_001d6320(Room *self, bool newArea);
void FUN_00234f04(void *display, int area, int room, int);
int FUN_0023c5e0(int number);            /* bit 1 of a flag byte in the game record */
void FUN_0023881c(TextSet *texts, const char *path);
void FUN_00238948(TextSet *texts);
void FUN_00238c14(TextSet *texts, const char *path);
void FUN_00238ce8(TextSet *texts);
void FUN_0028e6bc(void *script, int area);
void FUN_0029b4fc(void *items, const char *low, const char *high, int area);
void FUN_0029d130(void *doors, int area, int room);
}

static inline void LoadTexts(TextGroup *group, int area)
{
    FUN_00238ce8(&group->texts);
    FUN_00238948(&group->texts);
    if (group->bank) {
        delete group->bank;
        group->bank = 0;
    }
    char path[256];
    FUN_000143b0(path, DAT_00392094, area);
    group->bank = new TextBank;
    FUN_00110be0(group->bank, path);
    FUN_000143b0(path, DAT_003920c0, area);
    FUN_0023881c(&group->texts, path);
    FUN_000143b0(path, DAT_003920f0, area);
    FUN_00238c14(&group->texts, path);
}

extern "C" void FUN_001d5b8c(Room *self, int area, int room, int, bool newArea)
{
    if (DAT_003e48b4 != 0)
        DAT_003e48b4->Script::Stop();
    FUN_001d6320(self, newArea);
    int areaNumber = area + 1;
    int roomNumber = room + 1;
    if (DAT_003f3450 != 0) {
        FUN_001d0468(DAT_00391f58, DAT_00392604, DAT_00391fac, 3867);
        for (;;)
            ;
    }
    Avatar *avatar = new Avatar;
    if (avatar != 0)
        avatar = FUN_00131b48(avatar);
    DAT_003f3450 = avatar;
    if (newArea) {
        FUN_0001c684(DAT_003b7ebc, 1, DAT_00392618, areaNumber);
        LoadTexts(self->group, areaNumber);
        FUN_0028e6bc(self->cameraScript, areaNumber);
        FUN_0001c73c(DAT_003b7ebc);
        void *buffer = FUN_00010184(ARENA_TEMP, SOUND_BUFFER);
        FUN_0001bb2c(DAT_003b3e6c, buffer, SOUND_BUFFER);
        FUN_0001c5f4(DAT_003b7ebc, DAT_0039263c, areaNumber);
        FUN_001c6c2c(self->sound, area, 0);
        FUN_0001c73c(DAT_003b7ebc);
        void *region = FUN_0001c848();
        FUN_0001bb2c(DAT_003b3e6c, region, FUN_0001c8a0());
        FUN_000104e0(buffer);
        FUN_0001c5f4(DAT_003b7ebc, DAT_00392660, areaNumber);
        char low[128] = "data/lobby/L99";
        char high[128];
        FUN_000143b0(high, DAT_00392684, FUN_000661a8(self->itemNames, area, 0));
        FUN_0029b4fc(self->items, low, high, areaNumber);
        FUN_0001c73c(DAT_003b7ebc);
    }
    void *buffer = FUN_00010184(ARENA_TEMP, ROOM_BUFFER);
    FUN_0001bb2c(DAT_003b3e6c, buffer, ROOM_BUFFER);
    FUN_0001c5f4(DAT_003b7ebc, DAT_00392694, areaNumber, roomNumber);
    FUN_001d6148(self, areaNumber, roomNumber, 1);
    FUN_0001c73c(DAT_003b7ebc);
    void *region = FUN_0001c848();
    FUN_0001bb2c(DAT_003b3e6c, region, FUN_0001c8a0());
    FUN_000104e0(buffer);
    buffer = FUN_00010184(ARENA_TEMP, ROOM_BUFFER);
    FUN_0001bb2c(DAT_003b3e6c, buffer, ROOM_BUFFER);
    FUN_0001c5f4(DAT_003b7ebc, DAT_003926bc, areaNumber, roomNumber);
    Scene *scene = new Scene;
    if (scene != 0)
        FUN_001380b8(scene);
    FUN_001d4be0(self, DAT_003e48b4);
    DAT_003e48b4->Reset(areaNumber, roomNumber);
    FUN_0001c73c(DAT_003b7ebc);
    region = FUN_0001c848();
    FUN_0001bb2c(DAT_003b3e6c, region, FUN_0001c8a0());
    FUN_000104e0(buffer);
    FUN_0001c5f4(DAT_003b7ebc, DAT_003926e4, areaNumber, roomNumber);
    FUN_00138964(DAT_003e48b4, area, room);
    char path[256];
    FUN_000143b0(path, DAT_00392710, areaNumber, roomNumber);
    DAT_003e48b4->Load(path);
    FUN_0001c73c(DAT_003b7ebc);
    DAT_003f3450->Reset(0, 0);
    FUN_00132a58(DAT_003f3450);
    FUN_001354c4(DAT_003f3450, 0, -1, 1);
    FUN_001d4be0(self, DAT_003f3450);
    FUN_0029d130(self->doors, areaNumber, roomNumber);
    FUN_00234f04(DAT_003f3610, areaNumber, roomNumber, 0);
    int music = DAT_00392514[area][room];
    /* The last room of this area has no music while the flag of the same number is set. */
    if (area == AREA_GARDEN && room == ROOM_GARDEN_LAST && FUN_0023c5e0(AREA_GARDEN))
        music = BGM_NONE;
    FUN_001c6c80(self->sound, music);
}
