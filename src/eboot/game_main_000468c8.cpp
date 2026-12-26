/* HSTMATCH module=EBOOT.BIN start=0x000468c8 end=0x00046fc0 symbol=FUN_000468c8 lang=c++ data=0x002d052c helpers=FUN_00046564@0x00046564-0x00046590 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* The main function of the game: sets up the system callbacks, the screen, the font and the scene manager, shows the
   loading picture while the common data is loaded, and then runs one session after the other. */

/* the exception tables of new are off, as in the retail build */
#pragma exceptions off

/* Control and status register of the FPU. */
union FpuControl {
    unsigned value;
    struct {
        unsigned rounding : 2;
        unsigned flags : 5;
        unsigned enables : 5;
        unsigned cause : 6;
        unsigned unk18 : 14;
    } bits;
};

struct DateTime {
    unsigned short year;
    unsigned short month;
    unsigned short day;
    unsigned short hour;
    unsigned short minute;
    unsigned short second;
    unsigned microsecond;
};

struct mallinfo {
    int arena;
    int ordblks;
    int smblks;
    int hblks;
    int hblkhd;
    int usmblks;
    int fsmblks;
    int uordblks;
    int fordblks;
    int keepcost;
};

struct Style {
    float x, y;
    unsigned short unk8;
    float scaleX, scaleY;
    float spaceX, spaceY;
    signed char fixedWidth;
    short unk1e, unk20, unk22, unk24;

    Style();                                                                        /* 0x00046fc0 */
    Style(float x, float y, short unk8, float scaleX, float scaleY, float spaceX, float spaceY,
          unsigned char fixedWidth, int unk1e, int unk20, int unk22, int unk24);    /* 0x0004700c */
};

struct TextColor {
    unsigned char r, g, b, a;

    TextColor();                /* 0x00047004 */
};

struct Line {
    Style style;
    const unsigned short *text;     /* 0x28 */
    unsigned color;                 /* 0x2c */
};

enum { TEXT_MAX = 2048, LINE_MAX = 2048 };

/* Node of the draw list. */
struct DrawNode {
    virtual ~DrawNode();
    DrawNode();                     /* 0x0001f06c */

    char pad04[0x3c];
};

struct Font : DrawNode {
    Style style;                    /* 0x00040 */
    TextColor color;                /* 0x00068 */
    unsigned short text[TEXT_MAX];  /* 0x0006c */
    unsigned short *cursor;         /* 0x0106c */
    Line lines[LINE_MAX];           /* 0x01070 */
    Line *end;                      /* 0x19070 */
    char pad19074[0x190bc - 0x19074];

    Font() : style(0.0f, 0.0f, 0, 1.0f, 1.0f, 0.0f, 0.0f, 0, 0, 0, -32, 16) { Init(); }
    virtual ~Font();
    void Init();                    /* 0x00042a90 */
};

/* Object with a virtual destructor. */
struct Network {
    virtual ~Network();
};

struct FontSet {
    char pad00[0x0c];
    int unk0c;
    char pad10[0x42];
    char unk52;

    void Reset() { unk0c = 0; unk52 = 0; }
};

struct SlotList {
    int unk00[2];
    int unk08;
    char pad0c[0x41];
    char unk4d;

    void Reset() { unk08 = 0; unk4d = 0; }
};

struct SceneManager;
struct TexAnim;
struct Service;
struct Menu;

struct TextSettings {
    int unk00[2];
    int language;
};

typedef void (*SceneFn)();

extern "C" {
unsigned FUN_00022e20();                            /* read the FPU control register */
void FUN_00022e2c(FpuControl);                      /* write it */
int FUN_000143b0(char *, const char *, ...);        /* sprintf */
int FUN_002b78b0(const char *name, int (*func)(int, int, void *), void *);  /* create a callback */
void FUN_002b77f8(int callback);                    /* register it for the HOME menu */
int FUN_002b7710(const char *device, unsigned command, void *in, int inSize, void *out, int outSize);
int FUN_002b7d30(int slot, int callback);           /* register it for power events */
int FUN_002b7ca0(int id, int *value);               /* system parameter */
void FUN_002b7d28(DateTime *);                      /* local time */
void FUN_000133f4(unsigned seed);                   /* srand */
static void FUN_00046564(...);
void FUN_001bb5f8(int language);
void FUN_0002c52c();
void FUN_00047d7c();                                /* load the index of the disc */
void FUN_0001cbd0(int size);
void *FUN_0001cbfc();
unsigned FUN_0001cc54();
void FUN_0001bfb4(void *archive, void *buffer, unsigned size);
void FUN_0001bfc0(void *archive, int *);
void FUN_000fcbe4(int);
void FUN_000480f4();                                /* set up the graphics */
void FUN_0001efdc();
void FUN_0004f130(void *, int, int);
SceneManager *FUN_00197318(void *, Font *);
void FUN_00198d00(SceneManager *, int, SceneFn);
void FUN_00198d28(SceneManager *, SceneFn);
void FUN_00198d30(SceneManager *, SceneFn);
void FUN_00198de0(SceneManager *, SceneFn);
void FUN_00198de8(SceneManager *, SceneFn);
void FUN_000fc91c(const void *);
void FUN_0001c008(void *archive, void (*idle)());
void FUN_0001cad0(void *archive, int, const char *name);
void FUN_0001cb88(void *archive);
TexAnim *FUN_0005ffd8(void *, const void *names, int, int, int, int, void *);
void FUN_00050240(void *, int, unsigned);
void FUN_0001d7cc();
void FUN_00061e84();
void FUN_00000040();
void FUN_00000048(bool (*)());
bool FUN_000487c8();
void FUN_00047054();                                /* load the common data */
void FUN_00000018();
mallinfo FUN_0001298c();                            /* mallinfo */
void FUN_0004ee14(void *, int);
void FUN_000487bc(int);
void FUN_00047698();
void FUN_00048548();
void FUN_000487ec();
unsigned char FUN_00000030(bool *);
void FUN_00047920(bool resetFrame, bool active, unsigned char draw);
bool FUN_000487f4();
unsigned char FUN_002911c0(Service *);
void FUN_002911cc(Service *);
void FUN_0018c850();
void FUN_000ba78c(Network *);
void FUN_000ba504(Network *);
void FUN_0004784c();
void FUN_00103628(Menu *, int);
void FUN_0001f294(void *);
void FUN_002a4938();
void FUN_001c15c8(void *);
void FUN_00048258();
void FUN_00062150(float);
void FUN_002b7a78();                                /* wait for the next frame */
int FUN_00046820(int, int, void *);                 /* HOME menu callback */
int FUN_00046880(int, int, void *);                 /* Memory Stick callback */
int FUN_00291434(int, int, void *);                 /* power callback */
void FUN_0004642c();
void FUN_001c1d58();
void FUN_001c1d74();
void FUN_001c1e20();
void FUN_00195b90();
void FUN_00195ba0();
void FUN_001c1e60();
void FUN_001c1e98();

extern char DAT_0030ab9c[];
extern int DAT_00311010;
extern int DAT_00311014;
extern char DAT_00311170[];
extern Font *DAT_00310fc4;
extern SceneManager *DAT_0034176c;
extern TextSettings DAT_0034179c;
extern const char DAT_002cc950[];
extern const char DAT_002cc5c0[];
extern const char DAT_002cc790[];
extern char DAT_0030ebf4[];
extern const char DAT_002bc1c4[];
extern char DAT_00310ffc[];
extern TexAnim *DAT_00311000;
extern const char DAT_002d0438[];                   /* "%5.2f\n" */
extern const char DAT_002d0518[];                   /* "common/loading.xb" */
extern mallinfo DAT_0031102c;
extern unsigned char DAT_00310fd4;
extern int DAT_00310fd8;
extern Service *DAT_0034a818;
extern Network *DAT_00338ac4;
extern Menu *DAT_003415ac;
extern char DAT_0030fe20[];
extern FontSet *DAT_00331b84;
extern SlotList *DAT_0034a820;
extern char DAT_00341ccc[];
extern int DAT_00331b80;
}

/* Debug print: empty in the release build. The compiler sees that here and orders the calls around it accordingly. */
static void FUN_00046564(...)
{
}

static inline void SetupScenes()
{
    void *p = operator new(208);
    if (p)
        p = FUN_00197318(p, DAT_00310fc4);
    DAT_0034176c = (SceneManager *)p;
    FUN_00198d00(DAT_0034176c, 0, FUN_001c1d58);
    FUN_00198d00(DAT_0034176c, 1, FUN_001c1d74);
    FUN_00198d00(DAT_0034176c, 2, FUN_001c1e20);
    FUN_00198d28(DAT_0034176c, FUN_00195b90);
    FUN_00198d30(DAT_0034176c, FUN_00195ba0);
    FUN_00198de0(DAT_0034176c, FUN_001c1e60);
    FUN_00198de8(DAT_0034176c, FUN_001c1e98);
}

static inline const void *GetLoadingText()
{
    const void *text = 0;
    switch (DAT_0034179c.language) {
    case 0:
        text = DAT_002cc950;
        break;
    case 2:
        text = DAT_002cc5c0;
        break;
    case 3:
        text = DAT_002cc790;
        break;
    }
    return text;
}

static inline void ShowLoading()
{
    FUN_0001cad0(DAT_0030ebf4, 1, DAT_002d0518);
    void *p = operator new(60);
    if (p)
        p = FUN_0005ffd8(p, DAT_002bc1c4, 344, 240, 6, 2, DAT_00310ffc);
    DAT_00311000 = (TexAnim *)p;
    FUN_0001cb88(DAT_0030ebf4);
}

/* One session, until the game ends or is reset. */
static inline void RunSession()
{
    DAT_00310fd4 = 0;
    DAT_00310fd8 = 0;
    FUN_000487bc(0);
    FUN_00047698();
    do {
        FUN_00048548();
        FUN_000487ec();
        bool running = FUN_000487c8();
        unsigned char draw = FUN_00000030(&running);
        FUN_00047920(!running, !DAT_00310fd8, draw);
        if (DAT_00310fd8)
            DAT_00310fd8--;
        if (DAT_00310fd4)
            return;
    } while (!FUN_000487f4());

    if (DAT_0034a818 && FUN_002911c0(DAT_0034a818))
        FUN_002911cc(DAT_0034a818);
    FUN_0018c850();
    if (DAT_00338ac4) {
        FUN_000ba78c(DAT_00338ac4);
        FUN_000ba504(DAT_00338ac4);
        if (DAT_00338ac4)
            delete DAT_00338ac4;
        DAT_00338ac4 = 0;
    }
    FUN_0004784c();
    FUN_00103628(DAT_003415ac, 1);
    FUN_0001f294(DAT_0030fe20);
    FUN_002a4938();
    DAT_00331b84->Reset();
    DAT_0034a820->Reset();
    FUN_001c15c8(DAT_00341ccc);
    FUN_00048258();
}

static inline void WaitForStreams()
{
    for (int i = 0; i < 450; i++) {
        if (!DAT_00331b80)
            break;
        FUN_00062150(60.0f);
        FUN_002b7a78();
        FUN_00046564("Wait stream buffer releasing. remain %d\n", DAT_00331b80);
    }
}

static inline void RegisterCallbacks()
{
    char text[16];
    FUN_000143b0(text, DAT_002d0438, 0.01f);
    FUN_002b77f8(FUN_002b78b0("name", FUN_00046820, 0));
    int callback = FUN_002b78b0("ms", FUN_00046880, 0);
    FUN_002b7710("fatms0:", 0x02415821, &callback, sizeof callback, 0, 0);
    FUN_002b7d30(0, FUN_002b78b0("power", FUN_00291434, 0));
}

extern "C" void FUN_000468c8()
{
    /* round to zero, no exceptions */
    FpuControl control;
    control.value = FUN_00022e20();
    control.bits.rounding = 1;
    control.bits.enables = 0;
    FUN_00022e2c(control);

    RegisterCallbacks();

    int language = 1;
    int error = FUN_002b7ca0(8, &language);
    if (error)
        FUN_00046564("error! sceUtilityGetSystemParamInt == 0x%x\n", error);
    else
        FUN_001bb5f8(language);

    DateTime now;
    FUN_002b7d28(&now);
    FUN_000133f4(now.microsecond);
    FUN_0002c52c();
    FUN_00047d7c();
    FUN_0001cbd0(0x96000);
    void *buffer = FUN_0001cbfc();
    FUN_0001bfb4(DAT_0030ab9c, buffer, FUN_0001cc54());
    FUN_0001bfc0(DAT_0030ab9c, &DAT_00311010);
    FUN_000fcbe4(DAT_00311014);
    FUN_000480f4();
    FUN_0001efdc();
    FUN_0004f130(DAT_00311170, 0xe0000, 0xcc000);
    DAT_00310fc4 = new Font;
    SetupScenes();
    FUN_000fc91c(GetLoadingText());
    FUN_0001c008(DAT_0030ab9c, 0);
    ShowLoading();
    FUN_0001c008(DAT_0030ab9c, FUN_0004642c);
    FUN_00050240(DAT_00311170, 0, 1);
    FUN_0001d7cc();
    FUN_00061e84();
    FUN_00000040();
    FUN_00000048(FUN_000487c8);
    FUN_00047054();
    FUN_00000018();

    for (;;) {
        FUN_00046564("---------------------------------- %08x %08x\n", DAT_0031102c.uordblks, DAT_0031102c.arena);
        DAT_0031102c = FUN_0001298c();
        FUN_00046564("---------------------------------- %08x %08x\n", DAT_0031102c.uordblks, DAT_0031102c.arena);
        FUN_0004ee14(DAT_00311170, 0);
        RunSession();
        FUN_0001f294(DAT_0030fe20);
        WaitForStreams();
    }
}
