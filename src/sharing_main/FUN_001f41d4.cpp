/* HSTMATCH module=hstp_trans_main.prx start=0x001f41d4 end=0x001f4334 symbol=FUN_001f41d4 lang=c++ */
/* Clone of src/eboot/FUN_001e5fbc.cpp (hstclone.py tag dsn45) corrected by an AI agent (Codex, gpt-6.3-astra): index grouped pane items and read their display values; corrected by an AI agent (Claude Code, claude-opus-5-6): index the group array of the screen; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"
#include "hst/types.h"
#pragma opt_strength_reduction off

extern "C" {
extern void FUN_00105470(...);
extern void FUN_001f4334(...);
extern void FUN_001f4394(...);
}
struct VC_0 { virtual void d0(); virtual void m(int); };

typedef struct ItemList {
    char pad00[0x10];
    PaneItem **items;
    int count;
} ItemList;

typedef struct ItemGroup {
    ItemList *list;
    char pad04[0x8];
} ItemGroup;

typedef struct Screen {
    char pad00[0x1968];
    VC_0 *layer;
    char pad196c[0xdc];
    PaneItem *unk1a48;
    char pad1a4c[0x24];
    PaneItem *unk1a70;
    char pad1a74[0x48];
    ItemGroup groups[3];
} Screen;

extern "C" void FUN_001f41d4(Screen *param_1,u32 param_2,int param_3,u32 param_4,u32 param_5, u32 param_6,int param_7,int param_8,int iStackX_0,int iStackX_4, u8 uStackX_8)
{
  PaneItem *item;
  ItemList *list;
  int iVar4;

  param_1->layer->m(0);
  FUN_00105470(param_1->unk1a70,0);
  param_1->unk1a70->unk24 =
       param_1->unk1a70->unk28 + iStackX_0;
  FUN_00105470(param_1->unk1a48,0);
  param_1->unk1a48->unk24 =
       param_1->unk1a48->unk28 + iStackX_4;
  ItemGroup *groups = param_1->groups;
  ItemGroup *group = &groups[param_3];
  list = group->list;
  for (iVar4 = 0; iVar4 < list->count; iVar4++) {
    FUN_00105470(list->items[iVar4], iVar4 != param_7);
  }
  item = (group->list)->items[param_7];
  item->unk24 = item->unk28 + param_8;
  FUN_001f4394(param_1,param_5,param_4,param_6);
  FUN_001f4334(param_1,uStackX_8);
  return;
}
