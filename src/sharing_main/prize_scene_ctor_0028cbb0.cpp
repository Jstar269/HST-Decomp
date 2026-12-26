/* HSTMATCH module=hstp_trans_main.prx start=0x0028cbb0 end=0x0028cd04 symbol=__ct__10PrizeSceneFv lang=c++ */
/* Reconstruction by an AI agent: port of prize_scene_ctor_0027b8cc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/entry_pool.h"

enum { PRIZE_CAMERAS = 3 };

struct BlendCamera {
    char pad00[0x90];
    PoolEntry **entry;              /* 0x90 the slot of the entry that it was set from */
    int slot;                       /* 0x94 */
    char pad98[0xa0 - 0x98];
};

struct DrawNode {
    DrawNode();
    virtual ~DrawNode();
    char pad04[0x3c - 4];
};

/* The object of hst/blend_obj.h as a class: the shown camera and the two that it blends between. */
struct PrizeScene : DrawNode {
    BlendCamera *cams[PRIZE_CAMERAS]; /* 0x3c */
    PoolEntry *keys[PRIZE_CAMERAS]; /* 0x48 */
    int tableIndex;                 /* 0x54 */
    int unk58;
    int unk5c;
    int unk60;
    unsigned char unk64;            /* 0x64 */
    int pointIndex;                 /* 0x68 */
    float elapsed;                  /* 0x6c */
    int duration;                   /* 0x70 */
    int unk74;                      /* 0x74 */
    int overrideA, overrideB;       /* 0x78 */
    PrizeScene();
    virtual ~PrizeScene();
};

extern "C" {
extern PoolEntry *DAT_003f3b14;
void *FUN_00000bcc(unsigned size);
BlendCamera *FUN_0028de10(BlendCamera *);
void FUN_0028d378(PrizeScene *);
void FUN_0028d638(float duration, PrizeScene *, PoolEntry *from, PoolEntry *to);
void FUN_0028d698(PrizeScene *, int slot, PoolEntry *);
int FUN_0028dae4(PrizeScene *, int index);
PoolEntry *FUN_0028f060(int key, int *index);
}

/* Makes the three cameras and starts with the first entry of the table: shown at once, or blended to the entry that
   follows it. */
PrizeScene::PrizeScene()
{
    for (int i = 0; i < PRIZE_CAMERAS; i++) {
        cams[i] = 0;
        BlendCamera *camera = (BlendCamera *)FUN_00000bcc(sizeof(BlendCamera));
        if (camera)
            camera = FUN_0028de10(camera);
        cams[i] = camera;
        keys[i] = 0;
        cams[i]->entry = &keys[i];
        cams[i]->slot = i;
    }
    unk64 = 0;
    pointIndex = -1;
    elapsed = -1.0f;
    duration = 0;
    tableIndex = 0;
    unk58 = 0;
    unk5c = 0;
    unk60 = 0;
    unk74 = 0;
    FUN_0028d378(this);
    if (DAT_003f3b14[tableIndex].unk24 == 0) {
        keys[0] = &DAT_003f3b14[tableIndex];
        FUN_0028d698(this, 0, keys[0]);
    } else {
        int index;
        int frames = (int)DAT_003f3b14[tableIndex].unk2c;
        FUN_0028f060(DAT_003f3b14[tableIndex].unk34, &index);
        int next = FUN_0028dae4(this, index);
        FUN_0028d638((float)frames, this, &DAT_003f3b14[tableIndex], &DAT_003f3b14[next]);
    }
}
