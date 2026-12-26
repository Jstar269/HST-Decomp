/* HSTMATCH module=hstp_trans_main.prx start=0x001a9620 end=0x001a9bf8 symbol=FUN_001a9620 lang=c++ */
/* Reconstruction by an AI agent: port of title_screen_ctor_0019c3b8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the title screen: clears the match state but keeps the last chosen course, loads the title archive,
   creates the title resource (textures, menu, camera) in its logo state and loads the logo model. */
#define TITLE_SCREEN_VTABLE DAT_003b2498
#define TITLE_RESOURCE_VTABLE DAT_003b24fc
#define ObjectInit FUN_0001ec44
#define ReadLanguage FUN_001aa704
#define GetLanguage FUN_001aa710
#define TestFlag FUN_0023c5e0
#define ServicesReset FUN_00199038
#define MatchStateReset FUN_001cee20
#define EntriesScan FUN_0028ae60
#define MemoryAlign FUN_00010184
#define MemoryFree FUN_000104e0
#define ArchiveSetBuffer FUN_0001bb2c
#define ArchiveLoad FUN_0001c684
#define ArchiveLoadWait FUN_0001c5f4
#define ArchiveClose FUN_0001c73c
#define ArchiveBuffer FUN_0001c848
#define ArchiveBufferSize FUN_0001c8a0
#define SaveMenuState FUN_0019d040
#define LayoutInit FUN_0010873c
#define LayoutAdd FUN_001aa400
#define LayoutStart FUN_00108dac
#define LayoutReset FUN_001098a0
#define DequeInit FUN_0019cb58
#define BackgroundInit FUN_001a663c
#define RendererReset FUN_001aa4bc
#define GetTime FUN_002c7aa0
#define RandomSeed FUN_000133f4
#define Random FUN_0001342c
#define StringFormat FUN_000143b0
#define TextureInit FUN_000518d4
#define TextureDestroy FUN_000519d4
#define TextureLoad FUN_00051ad8
#define TextureSetDepth FUN_00051d38
#define TextInit FUN_001096ac
#define TextOpen FUN_00106d1c
#define MenuPanelInit FUN_001a9cb4
#define Vec4Init FUN_0006f4b4
#define Vec4Multiply FUN_00054e34
#define Vec4Copy FUN_000c77a0
#define MatrixFromQuaternion FUN_0001d5e4
#define CameraSetPosition FUN_001a9c90
#define CameraSetDirection FUN_001a9c6c
#define CameraSetUp FUN_001a9c48
#define CameraSetNear FUN_001a9c40
#define CameraSetFar FUN_001a9c38
#define CameraSetAngle FUN_001a9bf8
#define CameraSetPlane FUN_0005d42c
#define CameraSetLight FUN_0005d4fc
#define CameraSetColor FUN_0005d3f4
#define CameraSetView FUN_0005c85c
#define CameraApply FUN_0005c8e0
#define SetState FUN_001a6ba0
#define ModelInit FUN_00057840
#define ModelLoadMotion FUN_00057ff4
#define ModelStartMotion FUN_000587ac
#define ModelSetTime FUN_00059c1c
#define ModelSetFrame FUN_0005ff00
#define ModelSetSpeed FUN_00059ba8
#define ModelSetLoop FUN_00059ac0
#define ModelRestart FUN_00059d68
#define SlotsReset FUN_001c0d50
#define SlotsResize FUN_001c1f44
#define BackgroundTaskEnd FUN_00048e38
#define ModelsDelete FUN_002b40c8
#define SessionReset FUN_00292408
#define GAME DAT_003e1a08
#define SAVE DAT_003ea8e8
#define KEPT_COURSE DAT_003eaab4
#define KEPT_FLAG DAT_003eaab8
#define MATCH_STATE DAT_003eb004
#define ARCHIVE_MEMORY DAT_003b3e6c
#define ARCHIVE DAT_003b7ebc
#define SAVE_MENU DAT_003ea914
#define RENDERER DAT_003daec4
#define CAMERA DAT_003da704
#define SLOTS DAT_003eaad8
#define TEXT_GROUP DAT_00389388
#define TEXT_NAMES DAT_003891c8
#define TITLE_ARCHIVE DAT_00389370
#define TITLE_TEXTURE DAT_002d31e8
#define STRIP_TEXTURE DAT_002d31d0
#define LOGO_ARCHIVE DAT_002d3238
#define LOGO_MODEL DAT_002d3254
#define LOGO_FOLDER DAT_002d3224
#define LOGO_MOTION DAT_002d3204

enum { ARCHIVE_ALIGN = 64, ARCHIVE_SIZE = 0x100000, STATE_LOGO = 3 };

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));
struct Matrix {
    Vec4 row0, row1, row2, row3;
};

struct Texture {
    char pad00[0x48];
};
struct Model {
    char pad00[0xc0];
    bool loop;              /* 0xc0 */
    char padc1[0xc4 - 0xc1];
    float speed;            /* 0xc4 */
    char padc8[0xd0 - 0xc8];
    float startSpeed;       /* 0xd0 */
};
struct Session;
struct Game {
    char pad00[0x40];
    Session *session;       /* 0x40 */
};
struct Save {
    char pad00000[0x86d20];
    int course;             /* 0x86d20 */
};

struct TitleScreen;
struct TitleResource;
struct Text;
struct MenuPanel;
struct Camera;
struct Renderer;
struct SaveMenu;

void *operator new(unsigned size);
void *operator new[](unsigned size);

extern "C" {
void ObjectInit(void *);
void ReadLanguage(TitleScreen *);
int GetLanguage(TitleScreen *);
bool TestFlag(int);
void BackgroundTaskEnd(int);
void ModelsDelete();
void SessionReset(Session *);
extern Game *GAME;
void ServicesReset();
void MatchStateReset(void *);
void EntriesScan(int);
void *MemoryAlign(int align, int size);
void MemoryFree(void *);
void ArchiveSetBuffer(void *, void *buffer, int size);
void ArchiveLoad(void *, int, const char *format, ...);
void ArchiveLoadWait(void *, const char *name);
void ArchiveClose(void *);
void *ArchiveBuffer();
int ArchiveBufferSize();
int SaveMenuState(SaveMenu *);
void LayoutInit(void *);
void LayoutAdd(TitleResource *, void *);
void LayoutStart(TitleResource *);
void LayoutReset(TitleResource *);
void DequeInit(void *);
void BackgroundInit(void *);
void RendererReset(Renderer *);
void GetTime(void *);
void RandomSeed(unsigned);
int Random();
int StringFormat(char *, const char *format, ...);
void TextureInit(void *);
void TextureDestroy(void *, int);
void *FUN_000008d8(void *block, void *ctor, void *dtor, unsigned size, unsigned n);
void *FUN_00000a90(unsigned);
void TextureLoad(Texture *, const char *name, int);
void TextureSetDepth(Texture *, float);
void *TextInit(void *, const char *);
void TextOpen(Text *, const void *names, int);
void *MenuPanelInit(void *, Text *);
Vec4 *Vec4Init(Vec4 *, float x, float y, float z, float w);
void Vec4Copy(Vec4 *, const Vec4 &);
void MatrixFromQuaternion(Matrix *, const Vec4 *);
void CameraSetPosition(Camera *, const Vec4 *);
void CameraSetDirection(Camera *, const Vec4 *);
void CameraSetUp(Camera *, const Vec4 *);
void CameraSetNear(float, Camera *);
void CameraSetFar(float, Camera *);
void CameraSetAngle(float, Camera *);
void CameraSetPlane(Camera *, int, const Vec4 *);
void CameraSetLight(Camera *, int, const Vec4 *);
void CameraSetColor(Camera *, float r, float g, float b, float a);
void CameraSetView(Camera *, float x, float y, float width, float height, float centerX, float centerY);
void CameraApply(Camera *);
void SetState(TitleResource *, int);
void *ModelInit(void *, const char *name, const char *folder, int, int, int, int);
void ModelLoadMotion(Model *, int, const char *name, int, int);
void ModelStartMotion(Model *, int, int, float);
void ModelSetTime(float, Model *, int);
void ModelSetFrame(float, Model *);
void ModelSetSpeed(float, Model *, int);
void ModelSetLoop(Model *, int, int);
void ModelRestart(Model *, int);
void SlotsReset(void *);
void SlotsResize(void *, int);
extern char TITLE_SCREEN_VTABLE[], TITLE_RESOURCE_VTABLE[];
extern Save *SAVE;
extern int KEPT_COURSE;
extern bool KEPT_FLAG;
extern char MATCH_STATE[], ARCHIVE_MEMORY[], ARCHIVE[], SLOTS[];
extern SaveMenu *SAVE_MENU;
extern Renderer *RENDERER;
extern Camera *CAMERA;
extern const char TEXT_GROUP[], TITLE_ARCHIVE[], TITLE_TEXTURE[], STRIP_TEXTURE[], LOGO_ARCHIVE[], LOGO_MODEL[],
    LOGO_FOLDER[], LOGO_MOTION[];
extern const void *const TEXT_NAMES[];
}
extern "C" Vec4 Vec4Multiply(const Vec4 *, const Vec4 *);

struct TitleScreen {
    void *vtable;           /* 0x00 */
    char pad04[0x3c - 4];
    TitleResource *resource; /* 0x3c */
    int language;           /* 0x40 */
};

struct TitleResource {
    void *vtable;           /* 0x00 */
    char pad04[0x54 - 4];
    Texture *textures;      /* 0x54: the picture and the strip below it */
    int saveState;          /* 0x58 */
    MenuPanel *panel;       /* 0x5c */
    Text *text;             /* 0x60 */
    int frame;              /* 0x64 */
    char queue[0x80 - 0x68]; /* 0x68 */
    int random;             /* 0x80 */
    int unk84;              /* 0x84 */
    int idleFrames;         /* 0x88 */
    Model *logo;            /* 0x8c */
    int state;              /* 0x90 */
    char pad94[0xa0 - 0x94];
    char background[0x540 - 0xa0]; /* 0xa0 */

    TitleResource(TitleScreen *owner);
    void LoadLogo();
};

inline void SeedFromTime()
{
    unsigned time[2];
    GetTime(time);
    RandomSeed(time[0]);
}

inline void SetCameraLight()
{
    Vec4 plane, planeValue;
    Vec4Copy(&plane, *Vec4Init(&planeValue, -0.5f, 0.5f, -1.0f, 1.0f));
    CameraSetPlane(CAMERA, 0, &plane);
    Vec4 light;
    CameraSetLight(CAMERA, 0, Vec4Init(&light, 1.0f, 1.0f, 1.0f, 1.0f));
    CameraSetColor(CAMERA, 1.0f, 1.0f, 1.0f, 1.0f);
}

inline TitleResource::TitleResource(TitleScreen *owner)
{
    LayoutInit(this);
    vtable = TITLE_RESOURCE_VTABLE;
    textures = 0;
    saveState = 0;
    panel = 0;
    text = 0;
    DequeInit(queue);
    unk84 = 0;
    idleFrames = 900;
    logo = 0;
    BackgroundInit(background);
    RendererReset(RENDERER);
    state = 0;
    SeedFromTime();
    frame = 0;
    random = Random();
    saveState = SaveMenuState(SAVE_MENU);
    textures = (Texture *)FUN_000008d8(FUN_00000a90(2 * sizeof(Texture) + 16), (void *)TextureInit, (void *)TextureDestroy,
                                       sizeof(Texture), 2);
    char name[256];
    StringFormat(name, TITLE_TEXTURE, GetLanguage(owner));
    TextureLoad(&textures[0], name, 0);
    TextureLoad(&textures[1], STRIP_TEXTURE, 0);
    TextureSetDepth(&textures[0], 10.0f);
    TextureSetDepth(&textures[1], 10.0f);
    void *mem = operator new(208);
    if (mem != 0)
        mem = TextInit(mem, TEXT_GROUP);
    text = (Text *)mem;
    TextOpen(text, TEXT_NAMES, 3);
    LayoutAdd(this, text);
    mem = operator new(464);
    if (mem != 0)
        mem = MenuPanelInit(mem, text);
    panel = (MenuPanel *)mem;
    LayoutAdd(this, panel);
    LayoutStart(this);
    LayoutReset(this);
    Vec4 rotation, position;
    Vec4Init(&rotation, 0.0f, 0.0f, 0.0f, 1.0f);
    Vec4Init(&position, 0.0f, 0.0f, 0.08f, 1.0f);
    Matrix matrix;
    Vec4 direction;
    Vec4Copy(&direction, Vec4Multiply(&rotation, &position));
    MatrixFromQuaternion(&matrix, &direction);
    CameraSetPosition(CAMERA, &position);
    CameraSetDirection(CAMERA, &matrix.row2);
    CameraSetUp(CAMERA, &matrix.row1);
    CameraSetNear(0.001f, CAMERA);
    CameraSetFar(1000.0f, CAMERA);
    CameraSetAngle(41.0f, CAMERA);
    SetCameraLight();
    CameraSetView(CAMERA, 0.0f, 0.0f, 480.0f, 272.0f, 240.0f, 136.0f);
    CameraApply(CAMERA);
    SetState(this, STATE_LOGO);
}

inline void SetModelTime(Model *model, float time)
{
    ModelSetTime(time, model, -1);
    ModelSetFrame(time, model);
}

inline void SetModelSpeed(Model *model, float speed)
{
    ModelSetSpeed(speed, model, -1);
    model->speed = speed;
}

inline void SetModelLoop(Model *model, bool loop)
{
    ModelSetLoop(model, loop, -1);
    model->loop = loop;
}

inline void RestartModel(Model *model)
{
    ModelRestart(model, -1);
    model->startSpeed = model->speed;
}

inline void TitleResource::LoadLogo()
{
    const char *name = LOGO_MODEL;
    ArchiveLoadWait(ARCHIVE, LOGO_ARCHIVE);
    void *mem = operator new(432);
    if (mem != 0)
        mem = ModelInit(mem, name, LOGO_FOLDER, 0, 0, 0, 0);
    logo = (Model *)mem;
    ModelLoadMotion(logo, 0, LOGO_MOTION, 0, 0);
    ModelStartMotion(logo, 0, 0, 0.0f);
    SetModelTime(logo, 0.0f);
    SetModelSpeed(logo, 1.0f);
    SetModelLoop(logo, false);
    RestartModel(logo);
    SlotsReset(SLOTS);
    ArchiveClose(ARCHIVE);
}

extern "C" TitleScreen *FUN_001a9620(TitleScreen *self)
{
    ObjectInit(self);
    self->vtable = TITLE_SCREEN_VTABLE;
    self->resource = 0;
    BackgroundTaskEnd(1);
    ModelsDelete();
    SessionReset(GAME->session);
    ReadLanguage(self);
    KEPT_COURSE = SAVE->course;
    KEPT_FLAG = TestFlag(8);
    ServicesReset();
    MatchStateReset(MATCH_STATE);
    EntriesScan(2);
    SAVE->course = KEPT_COURSE;
    void *buffer = MemoryAlign(ARCHIVE_ALIGN, ARCHIVE_SIZE);
    ArchiveSetBuffer(ARCHIVE_MEMORY, buffer, ARCHIVE_SIZE);
    ArchiveLoad(ARCHIVE, 1, TITLE_ARCHIVE);
    self->resource = new TitleResource(self);
    ArchiveClose(ARCHIVE);
    self->resource->LoadLogo();
    SlotsResize(SLOTS, 0);
    void *memory = ArchiveBuffer();
    ArchiveSetBuffer(ARCHIVE_MEMORY, memory, ArchiveBufferSize());
    if (buffer != 0)
        MemoryFree(buffer);
    return self;
}
