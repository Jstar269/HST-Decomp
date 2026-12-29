/* HSTMATCH module=hstp_trans_main.prx start=0x000f3f98 end=0x000f4118 symbol=FUN_000f3f98 lang=c++ */
/* Clone of src/eboot/damp_five_slots_000ee8d0.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): reach the pane lists through their item array, and call the flag of the pane hidden, which is what it means; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"
#include "hst/scene.h"

extern "C" float fabsf(float);
extern "C" float FUN_0000bb5c(float);
extern "C" void FUN_00105470(PaneItem *, int);
extern "C" void FUN_00108a2c(ReplayPane *);
extern "C" void FUN_00108dac(ReplayPane *);
extern "C" void FUN_00116fd4(void *, int);
extern Scene *DAT_003e19f0;

/* Virtual view of a PaneLayer: slot 1 takes a hidden flag. */
struct LayerV
{
  virtual void v0();
  virtual void SetHidden(int hidden);
};

#define SCENE_FPS 30.0f

/* Per-frame update of the replay pane: the layer offsets ease toward zero (20% per frame, snapping inside 0.1);
   while the scene counts down, the remaining seconds are shown and the digit items are hidden at zero. */
extern "C" void FUN_000f3f98(ReplayPane *pane)
{
  if (pane->base.hidden == 0)
  {
    PaneLayer *l0 = pane->layer.item[0];
    float cur0 = l0->offset;
    PaneLayer *l1 = pane->layer.item[1];
    PaneLayer *l2 = pane->layer.item[2];
    PaneLayer *l3 = pane->layer.item[3];
    PaneLayer *l4 = pane->layer.item[4];
    float cur1 = l1->offset;
    float next0 = 0.0f;
    float delta = next0 - cur0;
    next0 = (fabsf(delta) >= 0.1f) ? (cur0 + delta * 0.2f) : next0;
    float next1 = 0.0f;
    delta = next1 - cur1;
    next1 = (fabsf(delta) >= 0.1f) ? (cur1 + delta * 0.2f) : next1;
    l0->offset = next0;
    l1->offset = next1;
    l2->offset = next0;
    l3->offset = next1;
    l4->offset = next0;
    if (pane->base.hidden == 0)
    {
      FUN_00108dac(pane);
    }
    if (DAT_003e19f0->unk68 != 0)
    {
      int seconds = (int)FUN_0000bb5c((float)DAT_003e19f0->timer / SCENE_FPS);
      ((LayerV *)pane->layer.item[4])->SetHidden(0);
      FUN_00116fd4(pane->unkA0, seconds);
      if (seconds < 1)
      {
        FUN_00105470(pane->item.item[0], 1);
        FUN_00105470(pane->item.item[1], 1);
        FUN_00105470(pane->item.item[4], 1);
        FUN_00105470(pane->item.item[5], 1);
      }
    }
    FUN_00108a2c(pane);
  }
}
