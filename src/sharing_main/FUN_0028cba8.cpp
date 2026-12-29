/* HSTMATCH module=hstp_trans_main.prx start=0x0028cba8 end=0x0028cbb0 symbol=@60@__dt__9ShopSceneFv lang=c++ vtables=0x003b2ec4 helpers=v2__9ShopSceneFv@0x0027f7e4-0x0027f7ec */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6); exact match verified; names and types await human review. */
/* The compiler's thunk of ShopScene's destructor for a call through its second base LayoutScreen. The compiler makes it together with the
 * class's tables of virtual functions, in the file that defines the first of its functions; that is the empty v2 here. */
#pragma RTTI off

#include "hst/scene_object.h"

struct ShopScene : SceneObject, LayoutScreen {
    virtual void v2();
    virtual ~ShopScene();
    virtual void Update();
    virtual void Draw();
};

void ShopScene::v2()
{
}
