/* HSTMATCH module=hstp_trans_main.prx start=0x0004699c end=0x00047318 symbol=FUN_0004699c lang=c++ data=0x00375c20 helpers=FUN_00046664@0x00046664-0x00046690 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. This side needs `exceptions off` while its twin at 0x000468c8 matches without it: without the pragma the pointer of `new ReceiveScreen`, which only this module has, is kept in a saved register across the constructor. */
/* The main function of the game: sets up the system callbacks, the screen, the font and the scene manager, shows the
   loading picture while the common data is loaded, and then runs one session after the other. The Sharing module's
   version of src/eboot/game_main_000468c8.cpp: when it was started to receive data, that session runs first. */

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

/* The screen that receives a data set. */
struct ReceiveScreen : DrawNode {
    ReceiveScreen();                /* 0x002ad3ec */
    virtual ~ReceiveScreen();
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
unsigned FUN_00022e48();                            /* read the FPU control register */
void FUN_00022e54(FpuControl);                      /* write it */
int FUN_000143b0(char *, const char *, ...);        /* sprintf */
int FUN_002c7650(const char *name, int (*func)(int, int, void *), void *);  /* create a callback */
void FUN_002c75d0(int callback);                    /* register it for the HOME menu */
int FUN_002c74f0(const char *device, unsigned command, void *in, int inSize, void *out, int outSize);
int FUN_002c7ab8(int slot, int callback);           /* register it for power events */
int FUN_002c7a40(int id, int *value);               /* system parameter */
void FUN_002c7ab0(DateTime *);                      /* local time */
void FUN_000133f4(unsigned seed);                   /* srand */
static void FUN_00046664(...);
void FUN_001c9340(int language);
void FUN_0002c554();
void FUN_0001c81c(int size);
void *FUN_0001c848();
unsigned FUN_0001c8a0();
void FUN_0001bb2c(void *archive, void *buffer, unsigned size);
void FUN_00102320(int);
void FUN_00048250();                                /* set up the graphics */
void FUN_0001ebb4();
void FUN_0004f984(void *, int, int);
SceneManager *FUN_001a3c68(void *, Font *);
void FUN_001a5704(SceneManager *, int, SceneFn);
void FUN_001a572c(SceneManager *, SceneFn);
void FUN_001a5734(SceneManager *, SceneFn);
void FUN_001a57e4(SceneManager *, SceneFn);
void FUN_001a57ec(SceneManager *, SceneFn);
void FUN_00102058(const void *);
void FUN_0001bb38(void *archive, void (*idle)());
void FUN_0001c66c(void *archive, const void *data);
void FUN_0001c73c(void *archive);
TexAnim *FUN_00060dc8(void *, const void *names, int, int, int, int, void *);
void FUN_00050b1c(void *, int, unsigned);
void FUN_0001d418();
void FUN_00062d08();
void FUN_00000040();
void FUN_00000048(bool (*)());
bool FUN_00048958();
void FUN_000473ac();                                /* load the common data */
void FUN_00000018();
mallinfo FUN_0001298c();                            /* mallinfo */
bool FUN_002af744();                                /* was the module started to receive data? */
void FUN_002c7700(int, int);
void FUN_000426c0(Font *, int, int);
void FUN_000429c8(Font *);
void FUN_0001ef34(void *, DrawNode *);
void FUN_0004f668(void *, int);
void FUN_0004894c(int);
void FUN_00047b1c();
void FUN_000486d8();
void FUN_0004897c();
unsigned char FUN_00000030(unsigned char *);
void FUN_00047da4(bool resetFrame, bool active, unsigned char draw);
bool FUN_00048984();
unsigned char FUN_002a28c8(Service *);
void FUN_002a28d4(Service *);
void FUN_00199030();
void FUN_000bdad0(Network *);
void FUN_000bd848(Network *);
void FUN_00047cd0();
void FUN_00108f54(Menu *, int);
void FUN_0001f054(void *);
void FUN_002b40c8();
void FUN_001cf7dc(void *);
void FUN_000483e8();
void FUN_00062fd4(float);
void FUN_002c7818();                                /* wait for the next frame */
int FUN_000468f4(int, int, void *);                 /* HOME menu callback */
int FUN_00046954(int, int, void *);                 /* Memory Stick callback */
int FUN_002a2a40(int, int, void *);                 /* power callback */
void FUN_0004652c();
void FUN_001cff6c();
void FUN_001cff88();
void FUN_001d0034();
void FUN_001a248c();
void FUN_001a249c();
void FUN_001d0074();
void FUN_001d00ac();

extern char DAT_003b3e6c[];
extern char DAT_003ba4b0[];
extern Font *DAT_003ba2c4;
extern SceneManager *DAT_003eaaac;
extern TextSettings DAT_003eaad8;
extern const char DAT_002ffe40[];
extern const char DAT_002ffab0[];
extern const char DAT_002ffc80[];
extern char DAT_003b7ebc[];
extern const char DAT_002cbf44[];
extern char DAT_003ba2fc[];
extern TexAnim *DAT_003ba300;
extern const char DAT_002f7610[];                   /* loading pictures */
extern const char DAT_002fa740[];
extern const char DAT_002fd6c0[];
extern int DAT_00374138;                            /* most memory used so far, in KB */
extern const char DAT_00375bf0[];                   /* "-> loading.xb0\n" */
extern const char DAT_00375c00[];                   /* "-> loading.xb2\n" */
extern const char DAT_00375c10[];                   /* "-> loading.xb3\n" */
extern const char DAT_00375b10[];                   /* "%5.2f\n" */
extern unsigned char DAT_003ba2d4;
extern int DAT_003ba2d8;
extern mallinfo DAT_003ba32c;
extern mallinfo DAT_003ba354;
extern Service *DAT_003f3b48;
extern Network *DAT_003e1e04;
extern Menu *DAT_003ea8ec;
extern char DAT_003b9120[];
extern FontSet *DAT_003daec4;
extern SlotList *DAT_003f3b50;
extern char DAT_003eb004[];
extern int DAT_003daec0;
}

/* Debug print: empty in this build too. The compiler sees that here and orders the calls around it accordingly. */
static void FUN_00046664(...)
{
}

static inline void SetupScenes()
{
    void *p = operator new(208);
    if (p)
        p = FUN_001a3c68(p, DAT_003ba2c4);
    DAT_003eaaac = (SceneManager *)p;
    FUN_001a5704(DAT_003eaaac, 0, FUN_001cff6c);
    FUN_001a5704(DAT_003eaaac, 1, FUN_001cff88);
    FUN_001a5704(DAT_003eaaac, 2, FUN_001d0034);
    FUN_001a572c(DAT_003eaaac, FUN_001a248c);
    FUN_001a5734(DAT_003eaaac, FUN_001a249c);
    FUN_001a57e4(DAT_003eaaac, FUN_001d0074);
    FUN_001a57ec(DAT_003eaaac, FUN_001d00ac);
}

static inline const void *GetLoadingText()
{
    const void *text = 0;
    switch (DAT_003eaad8.language) {
    case 0:
        text = DAT_002ffe40;
        break;
    case 2:
        text = DAT_002ffab0;
        break;
    case 3:
        text = DAT_002ffc80;
        break;
    }
    return text;
}

static inline void ShowLoading()
{
    switch (DAT_003eaad8.language) {
    case 0:
        FUN_0001c66c(DAT_003b7ebc, DAT_002f7610);
        FUN_00046664(DAT_00375bf0);
        break;
    case 2:
        FUN_0001c66c(DAT_003b7ebc, DAT_002fa740);
        FUN_00046664(DAT_00375c00);
        break;
    case 3:
        FUN_0001c66c(DAT_003b7ebc, DAT_002fd6c0);
        FUN_00046664(DAT_00375c10);
        break;
    }
    void *p = operator new(60);
    if (p)
        p = FUN_00060dc8(p, DAT_002cbf44, 344, 240, 6, 2, DAT_003ba2fc);
    DAT_003ba300 = (TexAnim *)p;
    FUN_0001c73c(DAT_003b7ebc);
}

static inline void WaitForStreams()
{
    for (int i = 0; i < 450; i++) {
        if (!DAT_003daec0)
            break;
        FUN_00062fd4(60.0f);
        FUN_002c7818();
        FUN_00046664("Wait stream buffer releasing. remain %d\n", DAT_003daec0);
    }
}

static inline void RegisterCallbacks()
{
    char text[16];
    FUN_000143b0(text, DAT_00375b10, 0.01f);
    FUN_002c75d0(FUN_002c7650("name", FUN_000468f4, 0));
    int callback = FUN_002c7650("ms", FUN_00046954, 0);
    FUN_002c74f0("fatms0:", 0x02415821, &callback, sizeof callback, 0, 0);
    FUN_002c7ab8(0, FUN_002c7650("power", FUN_002a2a40, 0));
}

extern "C" void FUN_0004699c()
{
    /* round to zero, no exceptions */
    FpuControl control;
    control.value = FUN_00022e48();
    control.bits.rounding = 1;
    control.bits.enables = 0;
    FUN_00022e54(control);

    RegisterCallbacks();

    int language = 1;
    int error = FUN_002c7a40(8, &language);
    if (error)
        FUN_00046664("error! sceUtilityGetSystemParamInt == 0x%x\n", error);
    else
        FUN_001c9340(language);

    DateTime now;
    FUN_002c7ab0(&now);
    FUN_000133f4(now.microsecond);
    FUN_0002c554();
    FUN_0001c81c(0x96000);
    void *buffer = FUN_0001c848();
    FUN_0001bb2c(DAT_003b3e6c, buffer, FUN_0001c8a0());
    FUN_00102320(0);
    FUN_00048250();
    FUN_0001ebb4();
    FUN_0004f984(DAT_003ba4b0, 0xe0000, 0xcc000);
    DAT_003ba2c4 = new Font;
    SetupScenes();
    FUN_00102058(GetLoadingText());
    FUN_0001bb38(DAT_003b3e6c, 0);
    ShowLoading();
    FUN_0001bb38(DAT_003b3e6c, FUN_0004652c);
    FUN_00050b1c(DAT_003ba4b0, 0, 1);
    FUN_0001d418();
    FUN_00062d08();
    FUN_00000040();
    FUN_00000048(FUN_00048958);
    FUN_000473ac();
    FUN_00000018();

    if (FUN_002af744()) {
        /* the session that receives a data set */
        FUN_002c7700(0, 40);
        FUN_00046664("---------------------------------- %08x %08x\n", DAT_003ba32c.uordblks, DAT_003ba32c.arena);
        DAT_003ba32c = FUN_0001298c();
        FUN_00046664("---------------------------------- %08x %08x\n", DAT_003ba32c.uordblks, DAT_003ba32c.arena);
        FUN_0004f668(DAT_003ba4b0, 0);
        FUN_000426c0(DAT_003ba2c4, 512, 512);
        DAT_003ba2d4 = 0;
        DAT_003ba2d8 = 0;
        FUN_0004894c(0);
        FUN_0001ef34(DAT_003b9120, new ReceiveScreen);
        do {
            FUN_000486d8();
            bool active = FUN_00048958();
            FUN_00047da4(!active, !DAT_003ba2d8, 1);
            if (DAT_003ba2d8)
                DAT_003ba2d8--;
        } while (!DAT_003ba2d4);
        FUN_0001f054(DAT_003b9120);
        WaitForStreams();
        FUN_000429c8(DAT_003ba2c4);
        FUN_002c7700(0, 38);
    }

    for (;;) {
        FUN_00046664("---------------------------------- %08x %08x\n", DAT_003ba354.uordblks, DAT_003ba354.arena);
        DAT_003ba354 = FUN_0001298c();
        FUN_00046664("---------------------------------- %08x %08x\n", DAT_003ba354.uordblks, DAT_003ba354.arena);
        FUN_0004f668(DAT_003ba4b0, 0);
        DAT_003ba2d4 = 0;
        DAT_003ba2d8 = 0;
        FUN_0004894c(0);
        FUN_00047b1c();
        for (;;) {
            FUN_000486d8();
            FUN_0004897c();
            unsigned char running = FUN_00048958();
            unsigned char draw = FUN_00000030(&running);
            FUN_00047da4(!running, !DAT_003ba2d8, draw);
            if (DAT_003ba2d8)
                DAT_003ba2d8--;
            if (DAT_003ba2d4)
                break;
            if (FUN_00048984()) {
                FUN_00046664("main memory used 0x%08x max 0x%08x\n", FUN_0001298c().uordblks, DAT_00374138 << 10);
                if (DAT_003f3b48 && FUN_002a28c8(DAT_003f3b48))
                    FUN_002a28d4(DAT_003f3b48);
                FUN_00199030();
                if (DAT_003e1e04) {
                    FUN_000bdad0(DAT_003e1e04);
                    FUN_000bd848(DAT_003e1e04);
                    if (DAT_003e1e04)
                        delete DAT_003e1e04;
                    DAT_003e1e04 = 0;
                }
                FUN_00047cd0();
                FUN_00108f54(DAT_003ea8ec, 1);
                FUN_0001f054(DAT_003b9120);
                FUN_002b40c8();
                DAT_003daec4->Reset();
                DAT_003f3b50->Reset();
                FUN_001cf7dc(DAT_003eb004);
                FUN_000483e8();
                break;
            }
        }
        FUN_0001f054(DAT_003b9120);
        WaitForStreams();
    }
}
