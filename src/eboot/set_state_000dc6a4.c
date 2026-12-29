/* HSTMATCH module=EBOOT.BIN start=0x000dc6a4 end=0x000dc820 symbol=FUN_000dc6a4 lang=c99 */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): type state fields and the current player status; exact match verified; names and types await human review. */
#include "hst/player_record.h"

typedef struct State {
    char pad00[0x3c];
    int unk3c;
    PlayerStatus *status;
    u8 unk44;
    char pad45[0x3];
    int unk48;
    u32 unk4c;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u8 unk5c;
    u8 unk5d;
    u8 unk5e;
    char pad5f[0x1];
    u8 unk60;
    u8 unk61;
    u8 unk62;
    u8 unk63;
    u8 unk64;
    u8 unk65;
    u8 unk66;
    u8 unk67;
    u32 unk68;
    u32 unk6c;
    u8 unk70;
    u8 unk71;
    u8 unk72;
    u8 unk73;
    u8 unk74;
    u8 unk75;
    char pad76[0x2];
    u32 unk78;
    u32 unk7c;
    u32 unk80;
    u8 unk84;
    u8 unk85;
    char pad86[0xa];
    u32 unk90;
    u32 unk94;
    u32 unk98;
    int unk9c;
    char pada0[0xc];
    u32 unkac;
    u8 unkb0;
    char padb1[0x7];
    u32 unkb8;
    u32 unkbc;
    char padc0[0x4];
    u32 unkc4;
    u32 unkc8;
    char padcc[0x4];
    u32 unkd0;
    u32 unkd4;
    char buffer[0x30];
    u8 unk108;
} State;

extern PlayerList *DAT_003386b0;
extern u8 DAT_0034189b;
extern u8 DAT_003419bb;
extern u32 * FUN_000114c0();
extern void FUN_000db868();

void FUN_000dc6a4(State *self,int param_2)
{
  u32 uVar1;

  self->unk3c = param_2;
  switch (param_2) {
  case 0:
      self->status = DAT_003386b0->status;
      FUN_000114c0(self->buffer,0,0x30);
      self->unkd0 = (u32)DAT_0034189b;
      self->unkc4 = 0;
      self->unkb8 = 0;
      self->unkd4 = (u32)DAT_003419bb;
      self->unkc8 = 0;
      self->unkbc = 0;
      self->unk48 = 1;
      self->unk4c = 1;
      self->unk50 = 0;
      self->unk54 = 0;
      self->unk58 = 1;
      self->unk108 = 0;
      FUN_000db868(self);
    break;
  case 1:
      self->unk44 = 1;
      if (self->unkb0 != 0) {
        self->unkb0 = 0;
        self->unk48 = -self->unk48;
      }
      uVar1 = self->unk54;
      self->unk50 = uVar1;
      if (self->unk9c >= 0) {
        FUN_000db868(self);
      }
      else {
        self->unk5c = 0;
        self->unk90 = 0;
        self->unk94 = 0xffffffff;
        self->unk98 = 0xffffffff;
        self->unkac = 0;
        self->unk64 = 0;
        self->unk65 = 0;
        self->unk66 = 0;
        self->unk67 = 0;
        self->unk68 = 3;
        self->unk6c = 0xd;
        self->unk70 = 0;
        self->unk78 = 0xffffffff;
        self->unk7c = 0;
        self->unk80 = 0;
        self->unk60 = 0;
        self->unk61 = 0;
        self->unk62 = 0;
        self->unk63 = 0;
        self->unk71 = 0;
        self->unk72 = 0;
        self->unk73 = 0;
        self->unk74 = 0;
        self->unk75 = 0;
        self->unk5d = 0;
        self->unk5e = 0;
        self->unk84 = 0;
        self->unk85 = 0;
      }

    break;
  case 2:
  case 3:
  default:
    break;
  }
  return;
}
