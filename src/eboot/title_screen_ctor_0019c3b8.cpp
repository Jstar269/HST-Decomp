/* HSTMATCH module=EBOOT.BIN start=0x0019c3b8 end=0x0019ca3c symbol=FUN_0019c3b8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the title screen: clears the match state but keeps the last chosen course, loads the title archive of
   the language, creates the save menu once and the title resource (textures, menu, install and save screens, camera),
   chooses its first state and loads the logo model. */
#define TITLE_SCREEN_VTABLE DAT_003091cc
#define TITLE_RESOURCE_VTABLE DAT_00309230
#define ObjectInit FUN_0001f06c
#define ObjectAdd FUN_0001f21c
#define ReadLanguage FUN_0019d23c
#define GetLanguage FUN_0019d268
#define TestFlag FUN_0022c988
#define ServicesReset FUN_0018c858
#define MatchStateReset FUN_001c0c0c
#define EntriesScan FUN_00279b7c
#define MemoryAlign FUN_00010184
#define MemoryFree FUN_000104e0
#define ArchiveSetBuffer FUN_0001bfb4
#define ArchiveLoad FUN_0001cad0
#define ArchiveLoadWait FUN_0001ca58
#define ArchiveClose FUN_0001cb88
#define ArchiveBuffer FUN_0001cbfc
#define ArchiveBufferSize FUN_0001cc54
#define SaveMenuInit FUN_0018ff74
#define SaveMenuState FUN_00190830
#define LayoutInit FUN_00102e38
#define LayoutAdd FUN_0019cec4
#define LayoutStart FUN_00103480
#define LayoutReset FUN_00103f74
#define DequeInit FUN_00190348
#define BackgroundInit FUN_00199b48
#define BackgroundReset FUN_00199ca0
#define RendererReset FUN_0019cf80
#define GetTime FUN_002b7d18
#define RandomSeed FUN_000133f4
#define Random FUN_0001342c
#define StringFormat FUN_000143b0
#define TextureInit FUN_00050fc0
#define TextureDestroy FUN_000510c0
#define TextureLoad FUN_000511c4
#define TextureSetDepth FUN_00051398
#define TextInit FUN_00103d80
#define TextOpen FUN_00101378
#define MenuPanelInit FUN_0019cb00
#define InstallScreenInit FUN_00294564
#define SaveScreenInit FUN_002a49d8
#define Vec4Init FUN_0006de18
#define Vec4Multiply FUN_000542e8
#define Vec4Copy FUN_000c3f38
#define MatrixFromQuaternion FUN_0001d998
#define CameraSetPosition FUN_0019cadc
#define CameraSetDirection FUN_0019cab8
#define CameraSetUp FUN_0019ca94
#define CameraSetNear FUN_0019ca8c
#define CameraSetFar FUN_0019ca84
#define CameraSetAngle FUN_0019ca44
#define CameraSetPlane FUN_0005c7a4
#define CameraSetLight FUN_0005c810
#define CameraSetColor FUN_0005c76c
#define CameraSetView FUN_0005bbd4
#define CameraApply FUN_0005bc58
#define StateHook FUN_0019ca3c
#define SetState FUN_0019a218
#define ModelInit FUN_00056bec
#define ModelLoadMotion FUN_000573a0
#define ModelStartMotion FUN_00057b58
#define ModelSetTime FUN_00058f38
#define ModelSetFrame FUN_0005f110
#define ModelSetSpeed FUN_00058ec4
#define ModelSetLoop FUN_00058ddc
#define ModelRestart FUN_00059084
#define SlotsReset FUN_001b2c20
#define SlotsResize FUN_001b3ce8
#define SAVE DAT_003415a8
#define KEPT_COURSE DAT_00341774
#define KEPT_FLAG DAT_00341778
#define MATCH_STATE DAT_00341ccc
#define ARCHIVE_MEMORY DAT_0030ab9c
#define ARCHIVE DAT_0030ebf4
#define SAVE_MENU DAT_003415d4
#define RENDERER DAT_00331b84
#define CAMERA DAT_003313c4
#define LAST_SCENE DAT_0034a67c
#define SLOTS DAT_0034179c
#define TEXT_GROUP DAT_002e1b44
#define TEXT_NAMES DAT_002e19a8
#define TITLE_ARCHIVE DAT_002e1b2c
#define TITLE_TEXTURE DAT_002c2cdc
#define STRIP_TEXTURE DAT_002c2cc4
#define LOGO_ARCHIVE DAT_002c2d2c
#define LOGO_MODEL DAT_002c2d48
#define LOGO_FOLDER DAT_002c2d18
#define LOGO_MOTION DAT_002c2cf8

enum { ARCHIVE_ALIGN = 64, ARCHIVE_SIZE = 0x100000, SCENE_LOGO = 28, SCENE_DEMO = 83, STATE_START = 1, STATE_LOGO = 3 };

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
void ObjectAdd(void *owner, void *object);
void ReadLanguage(TitleScreen *);
int GetLanguage(TitleScreen *);
bool TestFlag(int);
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
void *SaveMenuInit(void *);
int SaveMenuState(SaveMenu *);
void LayoutInit(void *);
void LayoutAdd(TitleResource *, void *);
void LayoutStart(TitleResource *);
void LayoutReset(TitleResource *);
void DequeInit(void *);
void BackgroundInit(void *);
void BackgroundReset(void *);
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
void *InstallScreenInit(void *);
void *SaveScreenInit(void *);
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
void StateHook();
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
extern int LAST_SCENE;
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
    TextOpen(text, TEXT_NAMES, 2);
    LayoutAdd(this, text);
    mem = operator new(464);
    if (mem != 0)
        mem = MenuPanelInit(mem, text);
    panel = (MenuPanel *)mem;
    LayoutAdd(this, panel);
    LayoutStart(this);
    LayoutReset(this);
    mem = operator new(64);
    if (mem != 0)
        mem = InstallScreenInit(mem);
    ObjectAdd(owner, mem);
    mem = operator new(3416);
    if (mem != 0)
        mem = SaveScreenInit(mem);
    ObjectAdd(owner, mem);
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
    BackgroundReset(background);
    StateHook();
    if (LAST_SCENE == SCENE_LOGO || LAST_SCENE == SCENE_DEMO)
        SetState(this, STATE_LOGO);
    else
        SetState(this, STATE_START);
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

extern "C" TitleScreen *FUN_0019c3b8(TitleScreen *self)
{
    ObjectInit(self);
    self->vtable = TITLE_SCREEN_VTABLE;
    self->resource = 0;
    ReadLanguage(self);
    KEPT_COURSE = SAVE->course;
    KEPT_FLAG = TestFlag(8);
    ServicesReset();
    MatchStateReset(MATCH_STATE);
    EntriesScan(2);
    SAVE->course = KEPT_COURSE;
    void *buffer = MemoryAlign(ARCHIVE_ALIGN, ARCHIVE_SIZE);
    ArchiveSetBuffer(ARCHIVE_MEMORY, buffer, ARCHIVE_SIZE);
    ArchiveLoad(ARCHIVE, 1, TITLE_ARCHIVE, GetLanguage(self));
    if (SAVE_MENU == 0) {
        void *mem = operator new(64);
        if (mem != 0)
            mem = SaveMenuInit(mem);
        ObjectAdd(self, mem);
    }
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
