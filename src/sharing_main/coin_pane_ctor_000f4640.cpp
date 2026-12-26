/* HSTMATCH module=hstp_trans_main.prx start=0x000f4640 end=0x000f4b48 symbol=__ct__10C_000f4640Fv lang=c++ data=0x0037dfc0 */
/* Reconstruction by an AI agent: port of coin_pane_ctor_000eef78.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Constructor (a real C++ one) of the coin-toss pane: loads the layout, the two coin models and sets up the camera and its two lights. */
#define COIN_PANE_CLASS C_000f4640      /* the class is named after its constructor's address */
#include "hst/coin_pane.h"

extern "C" {
extern const CoinMat DAT_002cc260;      /* identity */
extern char *DAT_0037de98[1];           /* layer names */
extern PaneItemDef DAT_0037df18[COIN_ITEM_COUNT];
extern float DAT_0037df9c;              /* length of the toss */
extern short DAT_0037dfac;              /* draw priority */
extern int DAT_0037dfb0;
extern float DAT_0037dfb4;              /* brightness of the main light */
extern const float DAT_0037dfb8;
extern const float DAT_0037dfbc;              /* field of view */

void FUN_00109a44(CoinPane *, const char *, int);
void FUN_00108e6c(CoinPane *, float);
void FUN_001090f4(CoinPane *, short);
PaneLayer *FUN_00109304(CoinPane *, const char *, int);
PaneItem *FUN_00108124(PaneLayer *, const char *);
void FUN_000143b0(char *, const char *, ...);
void *FUN_00000bcc(unsigned);
CoinModel *FUN_000577ec(void *);
void FUN_00057ff4(CoinModel *, int, const char *, int, int);
void FUN_000587ac(float, CoinModel *, int, int);
void FUN_00059c1c(CoinModel *, int, float);
void FUN_00059ba8(CoinModel *, int, float);
void FUN_00059ac0(CoinModel *, int, int);
void FUN_00055b64(CoinModel *, const CoinMat *);
CoinCamera *FUN_0005c2f8(void *);
void FUN_0005d42c(CoinCamera *, int, const CoinVec &);
void FUN_0005d4fc(CoinCamera *, int, const CoinVec &);
CoinVec *FUN_000224c0(CoinVec *, const CoinVec *, float);
float FUN_0000c018(float);
void FUN_0005c8e0(CoinCamera *);
void FUN_000f5070(CoinPane *);
}

inline CoinVec operator*(const CoinVec &v, float s)
{
    CoinVec r;
    FUN_000224c0(&r, &v, s);
    return r;
}

inline void SetFov(CoinCamera *camera, float degrees)
{
    camera->fovDeg = degrees;
    camera->tanHalf = FUN_0000c018(0.00872664625f * degrees);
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
    FUN_00109a44(this, "data/menu/inpane/inp_coin/inp_coin_00.lay", 0);
    FUN_00108e6c(this, 203010.0f);
    FUN_001090f4(this, DAT_0037dfac + 5);
    state = 0;
    ticks = 0;
    playing = 0;
    for (int i = 0; i < 1; i++)
        layer[i] = FUN_00109304(this, DAT_0037de98[i], 0);
    for (int i = 0; i < COIN_ITEM_COUNT; i++) {
        PaneItem *found = FUN_00108124(layer[DAT_0037df18[i].layer], DAT_0037df18[i].name);
        item[i] = found;
        DAT_0037df18[i].value = found->unk24;
    }
    headsTexture = item[COIN_ITEM_HEADS]->unk20;
    tailsTexture = item[COIN_ITEM_TAILS]->unk20;
    FUN_000143b0(dir, "data/menu/inpane/inp_coin/");
    for (int i = 0; i < 2; i++) {
        FUN_000143b0(path, "%scoin00_%s.psp.i3r", dir, i == 0 ? "a" : "b");
        void *mem = FUN_00000bcc(sizeof(CoinModel));
        if (mem != 0)
            mem = FUN_000577ec(mem);
        models[i] = (CoinModel *)mem;
        models[i]->Load(path, dir, 0, 0, 0, 0);
        FUN_000143b0(path, "%scoin00_%s.i3m", dir, i == 0 ? "a" : "b");
        FUN_00057ff4(models[i], 0, path, 0, 0);
        FUN_000587ac(0.0f, models[i], 0, 0);
        FUN_00059c1c(models[i], -1, 0.0f);
        FUN_00059ba8(models[i], -1, 1.0f);
        FUN_00059ac0(models[i], 0, -1);
    }
    model = models[0];
    CoinMat m = DAT_002cc260;
    FUN_00055b64(model, &m);
    void *mem = FUN_00000bcc(sizeof(CoinCamera));
    if (mem != 0)
        mem = FUN_0005c2f8(mem);
    camera = (CoinCamera *)mem;
    FUN_0005d42c(camera, 0, CoinVec(0.5f, 0.0f, -0.5f, 0.0f));
    FUN_0005d4fc(camera, 0, CoinVec(1.0f, 1.0f, 1.0f, 0.0f) * DAT_0037dfb4);
    FUN_0005d42c(camera, 1, CoinVec(0.0f, 0.0f, -1.0f, 0.0f));
    FUN_0005d4fc(camera, 1, CoinVec(1.0f, 1.0f, 1.0f, 0.0f) * 0.0f);
    camera->depthMax = DAT_0037dfb0;
    camera->depthMin = 0xffff;
    camera->nearZ = DAT_0037dfb8;
    SetFov(camera, DAT_0037dfbc);
    Set(camera->eye, 0.0f, 0.0f, 1.0f, 1.0f);
    Set(camera->at, 0.0f, 0.0f, -1.0f, 0.0f);
    FUN_0005c8e0(camera);
    angle = 0.0f;
    period = DAT_0037df9c;
    speed = 0.0f;
    offset = 0.0f;
    heads = 1;
    unkc0 = 0;
    unkc4 = 1;
    call = 1;
    FUN_000f5070(this);
}
