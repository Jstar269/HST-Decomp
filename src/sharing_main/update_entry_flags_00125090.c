/* HSTMATCH module=hstp_trans_main.prx start=0x00125090 end=0x00125188 symbol=FUN_00125090 lang=c99 */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): use typed settings, player flags and entry flags; exact match verified; names and types await human review. */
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

extern PlayerList *DAT_003e19f0;
extern Settings *DAT_003e1e84;
extern u32 DAT_003e1f60;
extern u8 DAT_003eaaf7;
extern u8 DAT_003eaaf8;
extern u32 FUN_00100fb0();
extern u32 FUN_001f8d98();
extern int FUN_001f8dac();

void FUN_00125090(EntryFlags *self)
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

  ptr = DAT_003e1e84;
  idx = ptr->index;
  uVar4 = DAT_003e19f0->players[idx]->unk144;
  uVar3 = ptr->unka0;

  if (uVar3 == uVar4 || uVar3 == (uVar4 ^ 1)) {
    cond = (uVar3 != 0);
    uVar1 = FUN_00100fb0(DAT_003e1f60);
    iVar2 = FUN_001f8dac(uVar1);
    if (iVar2 == 0) {
      if (cond != uVar4) {
        self->unk2c9 = 1;
      }
      else {
        self->unk2c8 = 1;
      }
    }
    uVar1 = FUN_00100fb0(DAT_003e1f60);
    iVar2 = FUN_001f8d98(uVar1, cond ^ 1);
    if (iVar2 == 0 && DAT_003eaaf7 == 0 && DAT_003eaaf8 == 0) {
      self->unk2ca = 1;
    }
  }
}
