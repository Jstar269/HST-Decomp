/* HSTMATCH module=hstp_trans_main.prx start=0x001228c0 end=0x00122a74 symbol=FUN_001228c0 lang=c99 */
/* Reconstruction by an AI agent: port of history_push_entry_001178f0.c from the other module, addresses and asserts taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the game object is the Scene of hst/scene.h; the step of the ring index and the value are written once; exact match verified; names and types await human review. */

#include "hst/scene.h"
#include "hst/wheel_state.h"

extern Scene *DAT_003e19f0;
extern const char DAT_0038024c[];
extern const char DAT_00380298[];
extern const char DAT_00380310[];
extern void FUN_00121eb4(const char *, ...);

/* Pushes src as the next entry of the nine-slot ring (optionally resetting the state first) and updates the ring indices. */
void FUN_001228c0(WheelState *self, const WheelEntry *src, int value, int reset)
{
  WheelEntry *entry;
  int idx2;

  if (DAT_003e19f0->state == 7) {
    return;
  }
  if (self->unk3c != 1 && self->unk3c != 2) {
    FUN_00121eb4(DAT_0038024c, DAT_00380310, DAT_00380298, 413);
    for (;;) {
    }
  }
  if (reset != 0) {
    self->unk4c = 0;
    self->unk50 = 0;
    self->unk54 = 0;
    self->unk58 = 0;
    self->unk5c = -1;
    self->unk60 = -1;
    self->unk64 = -1;
    self->unk6c = -1;
    self->unk40 = 0;
  }
  self->unk54 = value;
  self->unk5c++;
  self->unk5c %= WHEEL_SLOTS;
  entry = &self->ring[self->unk5c];
  entry->unk60 = value;
  entry->unk61 = reset;
  entry->unk00 = src->unk00;
  entry->unk10 = src->unk10;
  entry->unk20 = src->unk20;
  entry->unk24 = src->unk24;
  entry->unk28 = src->unk28;
  entry->unk2c = src->unk2c;
  entry->unk30 = src->unk30;
  entry->unk34 = src->unk34;
  entry->unk36 = src->unk36;
  entry->unk37 = src->unk37;
  entry->unk38 = src->unk38;
  entry->unk38 = self->unk58;
  entry->unk40 = 0;
  entry->unk50 = 0;
  entry->unk54 = 0;
  entry->unk58 = 0;
  entry->unk5c = 0;
  idx2 = (self->unk5c + 1) % WHEEL_SLOTS;
  self->unk64 = idx2;
  if (self->unk60 != idx2) {
    self->unk60 = 0;
  }
  else {
    self->unk60 = (idx2 + 1) % WHEEL_SLOTS;
  }
  self->unk6c = 0;
}
