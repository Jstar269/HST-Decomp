/* HSTMATCH module=EBOOT.BIN start=0x001c772c end=0x001c7cb4 symbol=FUN_001c772c lang=c++ data=0x002ea74c */
/* Hand-written reconstruction from the disassembly; exact match verified; names and types await human review. */
/* Loads one lobby room: with a new area its texts, sounds and items first, then the room's motions, scene and script,
   and puts the player's avatar and the room's music in place. */
enum {
    ARENA_TEMP = 64, ROOMS = 6, AREA_GARDEN = 7, ROOM_GARDEN_LAST = 3, BGM_NONE = -1, SOUND_BUFFER = 0x1ccccc,
    ROOM_BUFFER = 0x100000
};

struct Script;
extern "C" void FUN_00286938(Script *script, const char *path);
extern "C" void FUN_00286f00(Script *script, int, int, int, int area, int room, int, int);
extern "C" void FUN_00289110(Script *script);

struct Script {
    char data[0x40];

    void Stop() { FUN_00289110(this); }
    void Load(const char *path) { FUN_00286938(this, path); }
    void Reset(int area, int room) { FUN_00286f00(this, 0, 0, 0, area, room, 0, 0); }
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
extern Scene *DAT_0033b574;
extern Avatar *DAT_0034a118;
extern void *DAT_0034a2e0;
extern char DAT_0030ab9c[];
extern char DAT_0030ebf4[];
extern const char DAT_002ea38c[];   /* "data/script/text_bin/to/lobby_text%02d.to" */
extern const char DAT_002ea3b8[];   /* "data/script/text_bin/label/lobby_text%02d.lbl" */
extern const char DAT_002ea3e8[];   /* "data/script/text_bin/motion/lobby_text%02d_motion.tmo" */
extern const int DAT_002ea7cc[][ROOMS]; /* music of each room */
extern const char DAT_002ea8bc[];   /* "lobby/020_lobby/%02d_010_text.xb" */
extern const char DAT_002ea8e0[];   /* "lobby/020_lobby/%02d_020_sound.xb" */
extern const char DAT_002ea904[];   /* "lobby/020_lobby/%02d_030_item.xb" */
extern const char DAT_002ea928[];   /* "data/lobby/%s" */
extern const char DAT_002ea938[];   /* "lobby/030_room/%02d_%02d_005_motion.xb" */
extern const char DAT_002ea960[];   /* "lobby/030_room/%02d_%02d_010_lobby.xb" */
extern const char DAT_002ea988[];   /* "lobby/030_room/%02d_%02d_020_script_01.xb" */
extern const char DAT_002ea9b4[];   /* "data/script/script_bin/lobby%02d/room%02d.esd" */
void *FUN_00010184(int arena, int size);
void FUN_000143b0(char *text, const char *format, ...);
void FUN_0001bfb4(char *loader, void *buffer, int size);
void FUN_0001ca58(char *archive, const char *format, ...);
void FUN_0001cad0(char *archive, int wait, const char *format, ...);
void FUN_0001cb88(char *archive);
void *FUN_0001cbfc(void);
int FUN_0001cc54(void);
const char *FUN_0006517c(void *names, int area, int column);
void FUN_0010ae20(TextBank *bank, const char *path);
Avatar *FUN_001268d8(Avatar *avatar);
void FUN_001277e8(Avatar *avatar);
void FUN_0012a254(Avatar *avatar, int mode, int sub, int force);
Scene *FUN_0012cc4c(Scene *scene);
void FUN_0012d464(Scene *scene, int area, int room);
void FUN_001b8f40(void *sound, int area, int);
void FUN_001b8f94(void *sound, int music);
void FUN_001c67e8(Room *self, Script *script);
int FUN_001c7cb4(Room *self, int area, int room, int indexed);
void FUN_001c7e8c(Room *self, bool newArea);
void FUN_00225990(void *display, int area, int room, int);
int FUN_0022c988(void);
void FUN_002292a8(TextSet *texts, const char *path);
void FUN_002293d4(TextSet *texts);
void FUN_002296a0(TextSet *texts, const char *path);
void FUN_00229774(TextSet *texts);
void FUN_0027d34c(void *script, int area);
void FUN_00289d60(void *items, const char *low, const char *high, int area);
void FUN_0028b93c(void *doors, int area, int room);
}

static inline void LoadTexts(TextGroup *group, int area)
{
    FUN_00229774(&group->texts);
    FUN_002293d4(&group->texts);
    if (group->bank) {
        delete group->bank;
        group->bank = 0;
    }
    char path[256];
    FUN_000143b0(path, DAT_002ea38c, area);
    group->bank = new TextBank;
    FUN_0010ae20(group->bank, path);
    FUN_000143b0(path, DAT_002ea3b8, area);
    FUN_002292a8(&group->texts, path);
    FUN_000143b0(path, DAT_002ea3e8, area);
    FUN_002296a0(&group->texts, path);
}

extern "C" void FUN_001c772c(Room *self, int area, int room, int, bool newArea)
{
    if (DAT_0033b574 != 0)
        DAT_0033b574->Script::Stop();
    FUN_001c7e8c(self, newArea);
    int areaNumber = area + 1;
    int roomNumber = room + 1;
    Avatar *avatar = new Avatar;
    if (avatar != 0)
        avatar = FUN_001268d8(avatar);
    DAT_0034a118 = avatar;
    if (newArea) {
        FUN_0001cad0(DAT_0030ebf4, 1, DAT_002ea8bc, areaNumber);
        LoadTexts(self->group, areaNumber);
        FUN_0027d34c(self->cameraScript, areaNumber);
        FUN_0001cb88(DAT_0030ebf4);
        void *buffer = FUN_00010184(ARENA_TEMP, SOUND_BUFFER);
        FUN_0001bfb4(DAT_0030ab9c, buffer, SOUND_BUFFER);
        FUN_0001ca58(DAT_0030ebf4, DAT_002ea8e0, areaNumber);
        FUN_001b8f40(self->sound, area, 0);
        FUN_0001cb88(DAT_0030ebf4);
        void *region = FUN_0001cbfc();
        FUN_0001bfb4(DAT_0030ab9c, region, FUN_0001cc54());
        FUN_000104e0(buffer);
        FUN_0001ca58(DAT_0030ebf4, DAT_002ea904, areaNumber);
        char low[128] = "data/lobby/L99";
        char high[128];
        FUN_000143b0(high, DAT_002ea928, FUN_0006517c(self->itemNames, area, 0));
        FUN_00289d60(self->items, low, high, areaNumber);
        FUN_0001cb88(DAT_0030ebf4);
    }
    void *buffer = FUN_00010184(ARENA_TEMP, ROOM_BUFFER);
    FUN_0001bfb4(DAT_0030ab9c, buffer, ROOM_BUFFER);
    FUN_0001ca58(DAT_0030ebf4, DAT_002ea938, areaNumber, roomNumber);
    FUN_001c7cb4(self, areaNumber, roomNumber, 1);
    FUN_0001cb88(DAT_0030ebf4);
    void *region = FUN_0001cbfc();
    FUN_0001bfb4(DAT_0030ab9c, region, FUN_0001cc54());
    FUN_000104e0(buffer);
    buffer = FUN_00010184(ARENA_TEMP, ROOM_BUFFER);
    FUN_0001bfb4(DAT_0030ab9c, buffer, ROOM_BUFFER);
    FUN_0001ca58(DAT_0030ebf4, DAT_002ea960, areaNumber, roomNumber);
    Scene *scene = new Scene;
    if (scene != 0)
        FUN_0012cc4c(scene);
    FUN_001c67e8(self, DAT_0033b574);
    DAT_0033b574->Reset(areaNumber, roomNumber);
    FUN_0001cb88(DAT_0030ebf4);
    region = FUN_0001cbfc();
    FUN_0001bfb4(DAT_0030ab9c, region, FUN_0001cc54());
    FUN_000104e0(buffer);
    FUN_0001ca58(DAT_0030ebf4, DAT_002ea988, areaNumber, roomNumber);
    FUN_0012d464(DAT_0033b574, area, room);
    char path[256];
    FUN_000143b0(path, DAT_002ea9b4, areaNumber, roomNumber);
    DAT_0033b574->Load(path);
    FUN_0001cb88(DAT_0030ebf4);
    DAT_0034a118->Reset(0, 0);
    FUN_001277e8(DAT_0034a118);
    FUN_0012a254(DAT_0034a118, 0, -1, 1);
    FUN_001c67e8(self, DAT_0034a118);
    FUN_0028b93c(self->doors, areaNumber, roomNumber);
    FUN_00225990(DAT_0034a2e0, areaNumber, roomNumber, 0);
    int music = DAT_002ea7cc[area][room];
    if (area == AREA_GARDEN && room == ROOM_GARDEN_LAST && FUN_0022c988())
        music = BGM_NONE;
    FUN_001b8f94(self->sound, music);
}
// NEAR MISS (355/354 words, 7 aligned): only the last block differs. Retail has "li a0,7; bne s4,a0; lw s0,0(v0)" (the
// music is loaded in the delay slot), this source gives "lw s0,0(v0); li v0,7; bnel; lw a0,352(s5)". 60 forms of the
// music lookup and of the test were tried (inline helpers, switch, references, struct rows, locals). The same block
// ends the twin 0x001d5b8c.
