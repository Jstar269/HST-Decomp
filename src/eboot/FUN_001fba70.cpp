/* HSTMATCH module=EBOOT.BIN start=0x001fba70 end=0x001fba78 symbol=@60@__dt__10MatchSceneFv lang=c++ vtables=0x003094e0 helpers=Draw__10MatchSceneFv@0x001ef0fc-0x001ef1ac */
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
void FUN_001f2934(MatchScene *);
void FUN_001f293c(MatchScene *);
void FUN_001f2944(MatchScene *);
void FUN_001f294c(MatchScene *);
int FUN_001f92ec(MatchScene *);
void FUN_002199c8(void *);
}

void MatchScene::Draw()
{
    if (!active)
        return;

    FUN_001f2934(this);

    switch (mode) {
    case 1:
        FUN_001f293c(this);
        break;
    case 14:
        FUN_001f2944(this);
        break;
    case 16:
        FUN_001f294c(this);
        break;
    }

    if (FUN_001f92ec(this)) {
        if (helper != 0)
            FUN_002199c8(helper);
    }
}
