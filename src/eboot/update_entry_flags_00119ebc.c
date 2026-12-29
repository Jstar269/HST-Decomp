/* HSTMATCH module=EBOOT.BIN start=0x00119ebc end=0x00119fb4 symbol=FUN_00119ebc lang=c99 */
/* Clone of src/sharing_main/update_entry_flags_00125090.c (hstclone.py tag u4r2e) corrected by an AI agent (Codex, gpt-6.3-astra): use typed settings, player flags and entry flags; exact match verified; names and types await human review. */
#include "hst/player_record.h"

typedef struct Settings {
    char pad00[0x50];
    int index;
    char pad54[0x4c];
    u32 unka0;
} Settings;

typedef struct EntryFlags {
    char pad00[0x2c8];
    char unk2c8;
    char unk2c9;
    char unk2ca;
} EntryFlags;

extern PlayerList *DAT_003386b0;
extern Settings *DAT_00338b44;
extern u32 DAT_00338c20;
extern u8 DAT_003417bf;
extern u8 DAT_003417c0;
extern u32 FUN_000fb874();
extern u32 FUN_001eaaf4();
extern int FUN_001eab08();

void FUN_00119ebc(EntryFlags *self)
{
  u32 uVar1;
  int iVar2;
  u32 uVar3;
  u32 uVar4;
  int cond;
  Settings *ptr;
  int idx;

  self->unk2c8 = 0;
  self->unk2c9 = 0;
  self->unk2ca = 0;

  ptr = DAT_00338b44;
  idx = ptr->index;
  uVar4 = DAT_003386b0->players[idx]->unk144;
  uVar3 = ptr->unka0;

  if (uVar3 == uVar4 || uVar3 == (uVar4 ^ 1)) {
    cond = (uVar3 != 0);
    uVar1 = FUN_000fb874(DAT_00338c20);
    iVar2 = FUN_001eab08(uVar1);
    if (iVar2 == 0) {
      if (cond != uVar4) {
        self->unk2c9 = 1;
      }
      else {
        self->unk2c8 = 1;
      }
    }
    uVar1 = FUN_000fb874(DAT_00338c20);
    iVar2 = FUN_001eaaf4(uVar1, cond ^ 1);
    if (iVar2 == 0 && DAT_003417bf == 0 && DAT_003417c0 == 0) {
      self->unk2ca = 1;
    }
  }
}
