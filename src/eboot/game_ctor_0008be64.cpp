/* HSTMATCH module=EBOOT.BIN start=0x0008be64 end=0x0008c230 symbol=__ct__9MenuSceneFv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (structs from the far draft of lane ol2; retyped as a real constructor by Claude Code, claude-opus-5-6); exact match verified; names and types await human review. */
struct LoadingModel {
    LoadingModel();
    ~LoadingModel();
    virtual void i0();
    virtual void i1();
    virtual void Load(const char *, const char *, int, int, int, int);
    char pad[0x1b0 - 4];
};

struct Inner {
    int res;
};

struct Root {
    char pad[4];
    Inner *inner;
};

struct Del {
    virtual ~Del();
};

struct SceneList {
    char pad[0x10];
    SceneList();
    ~SceneList();
};

struct SceneMenuBase {
    virtual void s0();
    char pad04[0xc];
    SceneMenuBase();
};

struct SceneMenu : SceneMenuBase {
    SceneList listA;
    SceneList listB;
    SceneMenu() { }
    ~SceneMenu();
    virtual void s0();
};

struct SceneCamera {
    char pad[0x8a0 - 0x6d0];
    SceneCamera();
};

struct MenuScene {
    Root *root;
    char pad4[0x10 - 4];
    LoadingModel items[4];
    SceneCamera model;
    float lightA[4];
    float lightB[4];
    char pad8c0[0x8dc - 0x8c0];
    int colB;
    int colA;
    char pad8e4[0x990 - 0x8e4];
    SceneMenu menu;
    int mode;
    int mode2;
    unsigned char flag;
    char pad9c9[3];
    void *hud;
    void *heap;
    MenuScene();
};

extern "C" {
extern char DAT_0030ab9c[];
extern void *DAT_00310fc4;
extern char DAT_0030ebf4[];
extern char DAT_0030fe20[];
extern char DAT_002d25a4[];
extern char DAT_002d25bc[];
extern char DAT_002d25e4[];
extern char DAT_002d2614[];
extern char DAT_002d262c[];
extern char DAT_002d2658[];
extern char DAT_002d266c[];
extern char DAT_002d259c[];
extern char DAT_002d2670[];
extern float DAT_002bc410[];
extern void *DAT_003313c4;
extern Del *DAT_003386c0;
extern void *DAT_0034a820;
extern int DAT_002d2568;
extern int DAT_003386bc;
extern char DAT_0034a678[];
void *FUN_00010184(int, int);
void FUN_0001bfb4(void *, void *, int);
void FUN_00042698(void *, int, int);
void FUN_0001cad0(void *, int, const char *);
void *FUN_00000bcc(unsigned int);
void *FUN_0018ff74(void *);
void FUN_0001f21c(void *, void *);
Root *FUN_00102e38(void *);
void FUN_00104118(Root *, const char *, int);
void FUN_00102824(int);
void FUN_000573a0(LoadingModel *, int, const char *, int, int);
void FUN_00055044(LoadingModel *, const float *);
void FUN_0005ba78(void *, void *);
void FUN_0005bc58(void *);
void FUN_002800ac(void *);
void FUN_000651b8(void *, const char *, int, int, const char *);
void *FUN_00111044(void *, const char *, int);
void FUN_0001cb88(void *);
void FUN_0001ca58(void *, const char *);
void FUN_00291b8c(void *, int);
void FUN_00194030(int);
void *FUN_001b8bfc(void *);
void FUN_001b8cf8(void *);
void *FUN_0001cbfc(void);
int FUN_0001cc54(void);
void FUN_000104e0(void *);
void FUN_002345bc(void *, int);
void FUN_0008cb14(MenuScene *, int, int);
}

/* Builds the scene of the menus: its models, lights and task tree, the shared layouts and the mode to start in. */
MenuScene::MenuScene()
    : flag(0)
{
    hud = 0;
    heap = FUN_00010184(64, 0x200000);
    FUN_0001bfb4(DAT_0030ab9c, heap, 0x200000);
    FUN_00042698(DAT_00310fc4, 512, 512);
    FUN_0001cad0(DAT_0030ebf4, 1, DAT_002d25a4);
    void *p = FUN_00000bcc(64);
    if (p != 0)
        p = FUN_0018ff74(p);
    FUN_0001f21c(DAT_0030fe20, p);
    void *q = FUN_00000bcc(84);
    if (q != 0)
        q = FUN_00102e38(q);
    root = (Root *)q;
    FUN_00104118(root, DAT_002d25bc, 0);
    FUN_00102824(root->inner->res);
    for (unsigned i = 0; i < 4; i++) {
        items[i].Load(DAT_002d25e4, DAT_002d2614, 0, 0, 0, 0);
        FUN_000573a0(&items[i], 0, DAT_002d262c, 0, 0);
        FUN_00055044(&items[i], DAT_002bc410);
    }
    FUN_0005ba78(&model, DAT_003313c4);
    colA = 0xf100;
    colB = 0xff10;
    lightA[0] = 0.0f;
    lightA[1] = 0.0f;
    lightA[2] = 1.0f;
    lightA[3] = 1.0f;
    lightB[0] = 0.0f;
    lightB[1] = 0.0f;
    lightB[2] = -1.0f;
    lightB[3] = 0.0f;
    FUN_0005bc58(&model);
    void *t = FUN_00000bcc(4);
    if (t != 0)
        FUN_002800ac(t);
    FUN_000651b8(&menu, DAT_002d2658, 1, 0, DAT_002d266c);
    if (DAT_003386c0 != 0) {
        delete DAT_003386c0;
        DAT_003386c0 = 0;
    }
    void *m = FUN_00000bcc(44);
    if (m != 0)
        m = FUN_00111044(m, DAT_002d259c, 2);
    DAT_003386c0 = (Del *)m;
    FUN_0001cb88(DAT_0030ebf4);
    FUN_0001ca58(DAT_0030ebf4, DAT_002d2670);
    if (DAT_0034a820 != 0)
        FUN_00291b8c(DAT_0034a820, 0);
    FUN_0001cb88(DAT_0030ebf4);
    FUN_00194030(1);
    void *h = FUN_00000bcc(20);
    if (h != 0)
        h = FUN_001b8bfc(h);
    hud = h;
    FUN_001b8cf8(h);
    void *base = FUN_0001cbfc();
    FUN_0001bfb4(DAT_0030ab9c, base, FUN_0001cc54());
    if (heap != 0) {
        FUN_000104e0(heap);
        heap = 0;
    }
    if (DAT_002d2568 != 26) {
        mode = DAT_002d2568;
        mode2 = DAT_002d2568;
        DAT_002d2568 = 26;
    } else if (DAT_003386bc == 0) {
        mode = 27;
        mode2 = 27;
    } else {
        mode = 29;
        mode2 = 29;
    }
    FUN_002345bc(DAT_0034a678, mode);
    FUN_0008cb14(this, mode, 1);
}
