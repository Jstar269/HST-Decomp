/* HSTMATCH module=hstp_trans_main.prx start=0x0008d554 end=0x0008d950 symbol=__ct__9MenuSceneFv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6; started from the draft of lane big, itself a port of game_ctor_0008be64.cpp); exact match verified; names and types await human review. */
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
extern char DAT_003b3e6c[];
extern void *DAT_003ba2c4;
extern char DAT_003b7ebc[];
extern char DAT_003b9120[];
extern char DAT_00378660[];
extern char DAT_00378678[];
extern char DAT_003786a0[];
extern char DAT_003786d0[];
extern char DAT_003786e8[];
extern char DAT_00378714[];
extern char DAT_00378728[];
extern char DAT_0037872c[];
extern char DAT_00378758[];
extern char DAT_0037875c[];
extern char DAT_00378658[];
extern char DAT_00378768[];
extern float DAT_002cc260[];
extern void *DAT_003da704;
extern Del *DAT_003e1a00;
extern void *DAT_003f3b50;
extern int DAT_00378624;
extern char DAT_003f39a8[];
void *FUN_00010184(int, int);
void FUN_0001bb2c(void *, void *, int);
void FUN_000426c0(void *, int, int);
void FUN_0001c684(void *, int, const char *);
void *FUN_00000bcc(unsigned int);
void *FUN_0019c784(void *);
void FUN_0001ef34(void *, void *);
Root *FUN_0010873c(void *);
void FUN_00109a44(Root *, const char *, int);
void FUN_00108290(int);
void FUN_00057ff4(LoadingModel *, int, const char *, int, int);
void FUN_00055b64(LoadingModel *, const float *);
void FUN_0005c700(void *, void *);
void FUN_0005c8e0(void *);
void FUN_00291520(void *);
int FUN_002af744(void);
void FUN_0008d950(...);
int FUN_00066260(void *, const char *, int, int, const char *);
void *FUN_00119e58(void *, const char *, int);
void FUN_0001c73c(void *);
void FUN_0001c5f4(void *, const char *);
void FUN_002a3198(void *, int);
void FUN_001a0840(int);
void *FUN_001c68e8(void *);
void FUN_001c69e4(void *);
void *FUN_0001c848(void);
int FUN_0001c8a0(void);
void FUN_000104e0(void *);
void FUN_002446bc(void *, int);
void FUN_0008e25c(MenuScene *, int, int);
}

/* Builds the scene of the menus: its models, lights and task tree, the shared layouts and the mode to start in. */
MenuScene::MenuScene()
    : flag(0)
{
    hud = 0;
    heap = FUN_00010184(64, 0x200000);
    FUN_0001bb2c(DAT_003b3e6c, heap, 0x200000);
    FUN_000426c0(DAT_003ba2c4, 512, 512);
    FUN_0001c684(DAT_003b7ebc, 1, DAT_00378660);
    void *p = FUN_00000bcc(64);
    if (p != 0)
        p = FUN_0019c784(p);
    FUN_0001ef34(DAT_003b9120, p);
    void *q = FUN_00000bcc(84);
    if (q != 0)
        q = FUN_0010873c(q);
    root = (Root *)q;
    FUN_00109a44(root, DAT_00378678, 0);
    FUN_00108290(root->inner->res);
    for (unsigned i = 0; i < 4; i++) {
        items[i].Load(DAT_003786a0, DAT_003786d0, 0, 0, 0, 0);
        FUN_00057ff4(&items[i], 0, DAT_003786e8, 0, 0);
        FUN_00055b64(&items[i], DAT_002cc260);
    }
    FUN_0005c700(&model, DAT_003da704);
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
    FUN_0005c8e0(&model);
    void *t = FUN_00000bcc(4);
    if (t != 0)
        FUN_00291520(t);
    if (!FUN_00066260(&menu, DAT_00378714, 1, 0, DAT_00378728)) {
        FUN_0008d950(DAT_0037872c, DAT_00378758, DAT_0037875c, 866);
        for (;;) {
        }
    }
    if (DAT_003e1a00 != 0) {
        delete DAT_003e1a00;
        DAT_003e1a00 = 0;
    }
    void *m = FUN_00000bcc(44);
    if (m != 0)
        m = FUN_00119e58(m, DAT_00378658, 2);
    DAT_003e1a00 = (Del *)m;
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0001c5f4(DAT_003b7ebc, DAT_00378768);
    if (DAT_003f3b50 != 0)
        FUN_002a3198(DAT_003f3b50, 0);
    FUN_0001c73c(DAT_003b7ebc);
    FUN_001a0840(1);
    void *h = FUN_00000bcc(20);
    if (h != 0)
        h = FUN_001c68e8(h);
    hud = h;
    FUN_001c69e4(h);
    void *base = FUN_0001c848();
    FUN_0001bb2c(DAT_003b3e6c, base, FUN_0001c8a0());
    if (heap != 0) {
        FUN_000104e0(heap);
        heap = 0;
    }
    if (DAT_00378624 != 26) {
        mode = DAT_00378624;
        mode2 = DAT_00378624;
        DAT_00378624 = 26;
    } else if (FUN_002af744() != 0) {
        mode = 30;
        mode2 = 30;
    } else {
        mode = 27;
        mode2 = 27;
    }
    FUN_002446bc(DAT_003f39a8, mode);
    FUN_0008e25c(this, mode, 1);
}
