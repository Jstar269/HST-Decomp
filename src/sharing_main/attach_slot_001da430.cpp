/* HSTMATCH module=hstp_trans_main.prx start=0x001da430 end=0x001da640 symbol=FUN_001da430 lang=c++ */
/* Clone of src/eboot/attach_slot_001cbccc.cpp (hstclone.py tag nxc): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the typed members of its exemplar, the object and its handler typed; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. The table lookup is one inline helper used by both branches (retail's per-branch return joins), and the slot pointer is read once after the if/else. */
#include "hst/types.h"
#define HST_TEXT_BANK_SHARING
#include "hst/panel_data.h"

/* Object that can be attached to the panel. */
struct SlotObject {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual int Kind();
    char pad04[0x34 - 4];
    int unk34;              /* 0x34 string index of its text */
};

struct SlotHandler {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31(int, int);
};

extern "C" {
extern void FUN_0019709c(...);
extern TextBank * FUN_001991d4(...);
extern void FUN_001dbf68(...);
extern u8 * FUN_00238a68(void *, TextBank *, u32, int);
extern u32 FUN_00238d4c(...);
extern SlotHandler *FUN_0029a220(SlotObject *);
}

/* Text for string index idx of group 0 in a bank (placeholder strings when unloaded or out of range). */
static inline u8 *Lookup(TextBank *bank, int idx)
{
  if (bank->loaded == 0)
    return (u8 *)DAT_002d10d4;
  if (bank->header->groupCount < 1)
    return (u8 *)DAT_002d10d0;
  if ((idx < 0) || (idx >= bank->groups[0].count))
    return (u8 *)DAT_002d10cc;
  return (u8 *)bank->groups[0].strings[idx];
}

extern "C" void FUN_001da430(PanelOwner *owner, SlotObject *obj, u32 key, int bank_id)
{
  u8 *text;
  bool matched;
  PanelData *panel;
  int kind;
  u8 *found;
  SlotHandler *handler;

  if (obj != 0) {
    if (bank_id < 0) {
      kind = obj->unk34;
      text = Lookup(FUN_001991d4(7), kind);
    }
    else {
      text = Lookup(FUN_001991d4(0xc), bank_id);
    }
    panel = owner->panel;
    found = FUN_00238a68(panel->map34, panel->bank, key, 0);
    if (found != 0) {
      panel->unk63 = 0;
      panel->unk64 = 0;
      panel->text = found;
      panel->unk6c = 0;
      panel->unk70 = 0;
      FUN_0019709c(panel->unk20, text);
      FUN_001dbf68(panel, 2, 1);
    }
    panel->unk74 = -1;
    panel->unk78 = -1;
    FUN_00238d4c(panel->map34, key, 0);
    kind = obj->Kind();
    matched = kind == 2;
    if (!matched) {
      kind = obj->Kind();
      matched = kind == 3;
    }
    if (matched) {
      handler = FUN_0029a220(obj);
      handler->d31(0, 1);
      owner->panel->unk5c = obj;
    }
  }
}
