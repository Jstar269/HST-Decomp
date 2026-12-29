/* HSTMATCH module=hstp_trans_main.prx start=0x002c4854 end=0x002c485c symbol=@60@__dt__12NpcListSceneFv lang=c++ vtables=0x003b3264 helpers=Draw__12NpcListSceneFv@0x002c288c-0x002c28fc */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6); exact match verified; names and types await human review. */
/* The compiler's thunk of NpcListScene's destructor for a call through its second base LayoutScreen. The compiler makes it together with the
 * class's tables of virtual functions, in the file that defines the first of its functions; that is Draw here. */
#pragma RTTI off

#include "hst/scene_object.h"

struct NpcListScene : SceneObject, LayoutScreen {
    virtual void Draw();
    virtual ~NpcListScene();
    virtual void Update();

    unsigned char hidden;       /* 0x90 */
    char pad91[0x38c - 0x91];
    LayoutScreen *window;       /* 0x38c */
    char pad390[0x4a8 - 0x390];
    LayoutScreen *owned;        /* 0x4a8 deleted by the destructor */
};

void NpcListScene::Draw()
{
    if (hidden)
        return;
    DrawNodes();
    if (window != 0)
        window->DrawNodes();
    if (owned != 0)
        owned->DrawNodes();
}
