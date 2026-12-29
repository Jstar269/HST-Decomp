/* HSTMATCH module=hstp_trans_main.prx start=0x0020a188 end=0x0020a190 symbol=@60@__dt__10MatchSceneFv lang=c++ vtables=0x003b27ac helpers=Draw__10MatchSceneFv@0x001fd4f8-0x001fd5a8 */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6); exact match verified; names and types await human review. */
/* The compiler's thunk of MatchScene's destructor for a call through its second base PrizeState. The compiler makes it together with the
 * class's tables of virtual functions, in the file that defines the first of its functions; that is Draw here. */
#pragma RTTI off

#include "hst/scene_object.h"

/* Second base: the mode the scene is in. */
struct PrizeState {
    PrizeState();
    virtual ~PrizeState();
    virtual void v1();
    virtual void v2();
    int mode;                   /* 0x40 */
};

struct MatchScene : SceneObject, PrizeState {
    virtual void Draw();
    virtual ~MatchScene();
    virtual void Update();
    virtual void v4();

    char pad44[0x514 - 0x44];
    unsigned char active;       /* 0x514 set while the screen is on */
    char pad515[0x564 - 0x515];
    void *helper;               /* 0x564 */
};

extern "C" {
void FUN_00200d38(MatchScene *);
void FUN_00200d40(MatchScene *);
void FUN_00200d48(MatchScene *);
void FUN_00200d50(MatchScene *);
int FUN_002079a4(MatchScene *);
void FUN_00228ee0(void *);
}

void MatchScene::Draw()
{
    if (!active)
        return;

    FUN_00200d38(this);

    switch (mode) {
    case 1:
        FUN_00200d40(this);
        break;
    case 14:
        FUN_00200d48(this);
        break;
    case 16:
        FUN_00200d50(this);
        break;
    }

    if (FUN_002079a4(this)) {
        if (helper != 0)
            FUN_00228ee0(helper);
    }
}
