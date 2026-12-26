/* HSTMATCH module=EBOOT.BIN start=0x000eef78 end=0x000ef480 symbol=__ct__10C_000eef78Fv lang=c++ data=0x002d71e8 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Constructor (a real C++ one) of the coin-toss pane: loads the layout, the two coin models and sets up the camera and its two lights. */
#define COIN_PANE_CLASS C_000eef78      /* the class is named after its constructor's address */
#include "hst/coin_pane.h"

extern "C" {
extern const CoinMat DAT_002bc410;      /* identity */
extern char *DAT_002d70c0[1];           /* layer names */
extern PaneItemDef DAT_002d7140[COIN_ITEM_COUNT];
extern float DAT_002d71c4;              /* length of the toss */
extern short DAT_002d71d4;              /* draw priority */
extern int DAT_002d71d8;
extern float DAT_002d71dc;              /* brightness of the main light */
extern const float DAT_002d71e0;
extern const float DAT_002d71e4;              /* field of view */

void FUN_00104118(CoinPane *, const char *, int);
void FUN_00103540(CoinPane *, float);
void FUN_001037c8(CoinPane *, short);
PaneLayer *FUN_001039d8(CoinPane *, const char *, int);
PaneItem *FUN_001026b8(PaneLayer *, const char *);
void FUN_000143b0(char *, const char *, ...);
void *FUN_00000bcc(unsigned);
CoinModel *FUN_00056b98(void *);
void FUN_000573a0(CoinModel *, int, const char *, int, int);
void FUN_00057b58(float, CoinModel *, int, int);
void FUN_00058f38(CoinModel *, int, float);
void FUN_00058ec4(CoinModel *, int, float);
void FUN_00058ddc(CoinModel *, int, int);
void FUN_00055044(CoinModel *, const CoinMat *);
CoinCamera *FUN_0005b670(void *);
void FUN_0005c7a4(CoinCamera *, int, const CoinVec &);
void FUN_0005c810(CoinCamera *, int, const CoinVec &);
CoinVec *FUN_00022498(CoinVec *, const CoinVec *, float);
float FUN_0000c000(float);
void FUN_0005bc58(CoinCamera *);
void FUN_000ef9a8(CoinPane *);
}

inline CoinVec operator*(const CoinVec &v, float s)
{
    CoinVec r;
    FUN_00022498(&r, &v, s);
    return r;
}

inline void SetFov(CoinCamera *camera, float degrees)
{
    camera->fovDeg = degrees;
    camera->tanHalf = FUN_0000c000(0.00872664625f * degrees);
}

inline void Set(CoinVec &v, float x, float y, float z, float w)
{
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
}

COIN_PANE_CLASS::COIN_PANE_CLASS()
{
    char dir[256];
    char path[256];

    model = 0;
    camera = 0;
    cursor = 0;
    FUN_00104118(this, "data/menu/inpane/inp_coin/inp_coin_00.lay", 0);
    FUN_00103540(this, 203010.0f);
    FUN_001037c8(this, DAT_002d71d4 + 5);
    state = 0;
    ticks = 0;
    playing = 0;
    for (int i = 0; i < 1; i++)
        layer[i] = FUN_001039d8(this, DAT_002d70c0[i], 0);
    for (int i = 0; i < COIN_ITEM_COUNT; i++) {
        PaneItem *found = FUN_001026b8(layer[DAT_002d7140[i].layer], DAT_002d7140[i].name);
        item[i] = found;
        DAT_002d7140[i].value = found->unk24;
    }
    headsTexture = item[COIN_ITEM_HEADS]->unk20;
    tailsTexture = item[COIN_ITEM_TAILS]->unk20;
    FUN_000143b0(dir, "data/menu/inpane/inp_coin/");
    for (int i = 0; i < 2; i++) {
        FUN_000143b0(path, "%scoin00_%s.psp.i3r", dir, i == 0 ? "a" : "b");
        void *mem = FUN_00000bcc(sizeof(CoinModel));
        if (mem != 0)
            mem = FUN_00056b98(mem);
        models[i] = (CoinModel *)mem;
        models[i]->Load(path, dir, 0, 0, 0, 0);
        FUN_000143b0(path, "%scoin00_%s.i3m", dir, i == 0 ? "a" : "b");
        FUN_000573a0(models[i], 0, path, 0, 0);
        FUN_00057b58(0.0f, models[i], 0, 0);
        FUN_00058f38(models[i], -1, 0.0f);
        FUN_00058ec4(models[i], -1, 1.0f);
        FUN_00058ddc(models[i], 0, -1);
    }
    model = models[0];
    CoinMat m = DAT_002bc410;
    FUN_00055044(model, &m);
    void *mem = FUN_00000bcc(sizeof(CoinCamera));
    if (mem != 0)
        mem = FUN_0005b670(mem);
    camera = (CoinCamera *)mem;
    FUN_0005c7a4(camera, 0, CoinVec(0.5f, 0.0f, -0.5f, 0.0f));
    FUN_0005c810(camera, 0, CoinVec(1.0f, 1.0f, 1.0f, 0.0f) * DAT_002d71dc);
    FUN_0005c7a4(camera, 1, CoinVec(0.0f, 0.0f, -1.0f, 0.0f));
    FUN_0005c810(camera, 1, CoinVec(1.0f, 1.0f, 1.0f, 0.0f) * 0.0f);
    camera->depthMax = DAT_002d71d8;
    camera->depthMin = 0xffff;
    camera->nearZ = DAT_002d71e0;
    SetFov(camera, DAT_002d71e4);
    Set(camera->eye, 0.0f, 0.0f, 1.0f, 1.0f);
    Set(camera->at, 0.0f, 0.0f, -1.0f, 0.0f);
    FUN_0005bc58(camera);
    angle = 0.0f;
    period = DAT_002d71c4;
    speed = 0.0f;
    offset = 0.0f;
    heads = 1;
    unkc0 = 0;
    unkc4 = 1;
    call = 1;
    FUN_000ef9a8(this);
}
