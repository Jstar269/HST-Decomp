/* HSTMATCH module=hstp_trans_main.prx start=0x001da890 end=0x001daa88 symbol=FUN_001da890 lang=c++ */
/* Reconstruction by an AI agent: port of slot_name_apply_001cc190.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct ItemList { char pad[0x50]; unsigned count; };
extern const char DAT_00391f58[];
extern const char DAT_00392974[];
extern const char DAT_00391fac[];
extern "C" void FUN_001d0468(const char *, ...);

/* The shared text lookup uses this module's fallback strings. */
#define DAT_002c0e20 DAT_002d10d4
#define DAT_002c0e1c DAT_002d10d0
#define DAT_002c0e18 DAT_002d10cc
#include "hst/types.h"
#include "hst/name_box_owner.h"

#define SLOT_NAME_BANK 7       /* text bank the item names are looked up in */
#define NAME_KEY_SIZE 256

extern "C" {
extern u8 DAT_00391ff0;
extern void FUN_0019709c(u32, u8 *);
extern TextBank * FUN_001991d4(int);
extern void FUN_001d9e2c(NameBoxOwner *, void *, int, u32);
extern void FUN_001dbf68(PanelData *, int, int);
extern u8 * FUN_00238a68(void *, TextBank *, void *, int);
extern u32 FUN_00238d4c(void *, void *, int);
}

/* Name for string index idx of group 0 in a bank (placeholder strings when unloaded or out of range). */
static inline u8 *Lookup(TextBank *bank, int idx)
{
  if (bank->loaded == 0)
    return (u8 *)DAT_002d10d4;
  if (bank->header->groupCount < 1)
    return (u8 *)DAT_002d10d0;
  if (idx < 0 || !(idx < bank->groups[0].count))
    return (u8 *)DAT_002d10cc;
  return (u8 *)bank->groups[0].strings[idx];
}

/* Shows the name built from `source`/`arg` on the panel: the default text when index < 0, otherwise the text for the indexed item (which is also stored as the panel selection). */
extern "C" void FUN_001da890(NameBoxOwner *self,int source,u32 arg,int index)
{
  u8 *found;
  PanelData *panel;
  register NameBoxItem *item;
  u8 *text;
  u8 keyBuf [NAME_KEY_SIZE];

  if (source != 0) {
    FUN_001d9e2c(self,keyBuf,source,arg);
    if (index < 0) {
      panel = self->panel;
      found = FUN_00238a68(panel->map34,panel->bank,keyBuf,0);
      if (found != 0) {
        panel->unk63 = 0;
        panel->unk64 = 0;
        panel->text = found;
        panel->unk6c = 0;
        panel->unk70 = 0;
        FUN_0019709c(panel->unk20,&DAT_00391ff0);
        FUN_001dbf68(panel,2,1);
      }
      panel->unk74 = -1;
      panel->unk78 = -1;
      FUN_00238d4c(panel->map34,keyBuf,0);
    }
    else {
      if (!((unsigned)index < ((ItemList *)self)->count)) { FUN_001d0468(DAT_00391f58, DAT_00392974, DAT_00391fac, 5523); for (;;) {} }
      item = self->items[index];
      text = Lookup(FUN_001991d4(SLOT_NAME_BANK),item->kind);
      panel = self->panel;
      found = FUN_00238a68(panel->map34,panel->bank,keyBuf,0);
      if (found != 0) {
        panel->unk63 = 0;
        panel->unk64 = 0;
        panel->text = found;
        panel->unk6c = 0;
        panel->unk70 = 0;
        FUN_0019709c(panel->unk20,text);
        FUN_001dbf68(panel,2,1);
      }
      panel->unk74 = -1;
      panel->unk78 = -1;
      FUN_00238d4c(panel->map34,keyBuf,0);
      self->panel->unk5c = item;
    }
  }
}
