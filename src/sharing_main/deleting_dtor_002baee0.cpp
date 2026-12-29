/* HSTMATCH module=hstp_trans_main.prx start=0x002baee0 end=0x002bb0b8 symbol=FUN_002baee0 lang=c++ */
/* Clone of src/eboot/deleting_dtor_002ab724.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): HistoryScreen of hst/vshistory.h, the two string pairs destroyed by their own destructor, and the four parts typed once in a shared header; exact match verified; names and types await human review. */
#include "hst/types.h"
#define HST_TEXT_BANK_SHARING
#include "hst/vshistory_parts.h"

struct HistoryEntry { virtual ~HistoryEntry(); };

struct EntryInfo {
  char pad00[0x24];
  u32 unk24; /* 0x24 */
  u32 unk28; /* 0x28 */
};
struct EntryOwner {
  char pad00[0x70];
  EntryInfo *info; /* 0x70 */
};

extern "C" {
extern u8 DAT_003b31c8;
extern u32 DAT_003ea914;
extern u32 DAT_003eaad8;
extern void FUN_00000a00(...);
extern u32 * FUN_0001ed28(...);
extern EntryOwner * FUN_0019d040(u32);
extern int FUN_0019d04c(...);
extern void FUN_001c170c(...);
extern void FUN_001c20b8(...);
}

/* Deleting destructor of the screen: stop its sounds, delete the four parts and the entry, then the base. */
extern "C" HistoryScreen * FUN_002baee0(HistoryScreen *self,short delete_flag)
{
  EntryOwner *owner;
  u32 value;
  
  if (self != (HistoryScreen *)0x0) {
    self->vtbl = &DAT_003b31c8;
    FUN_001c20b8(&DAT_003eaad8);
    FUN_001c170c(&DAT_003eaad8,4);
    if (self->common != (CommonPanel *)0x0) {
      delete self->common;
      self->common = 0;
    }
    if (self->page1 != (Page1 *)0x0) {
      delete self->page1;
      self->page1 = 0;
    }
    if (self->page2 != (Page2 *)0x0) {
      delete self->page2;
      self->page2 = 0;
    }
    if (self->page3 != (Page3 *)0x0) {
      delete self->page3;
      self->page3 = 0;
    }
    if (DAT_003ea914 != 0) {
      owner = FUN_0019d040(DAT_003ea914);
      value = FUN_0019d04c(DAT_003ea914);
      if (owner != 0) {
        owner->info->unk24 = 0x3f;
        owner->info->unk28 = value;
      }
    }
    if (self->entry != (HistoryEntry *)0x0) {
      delete self->entry;
      self->entry = 0;
    }
    self->label.~StrPair();
    self->text.~StrPair();
    FUN_0001ed28(self,0);
    if (0 < delete_flag) {
      FUN_00000a00(self);
    }
  }
  return self;
}
