/* HSTMATCH module=hstp_trans_main.prx start=0x00233178 end=0x00233324 symbol=FUN_00233178 lang=c++ rodata=0x002d9fa4 */
/* Clone of src/eboot/set_slot_entry_00223c04.cpp (hstclone.py tag c21sn4s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): map one-based kinds to pane IDs and alternate the active entry when it changes; exact match verified; names and types await human review. */
#include "hst/dual_entry_pane.h"

extern "C" {
extern float DAT_003f35c0;
extern float DAT_003f35c4;
extern float DAT_003f35d0;
extern float DAT_003994b4;
extern float DAT_003994b8;
void FUN_00233354(DualEntryPane *);
}

static inline float Clamp(const float &value, const float &lo, const float &hi)
{
  return value < lo ? lo : (!(value > hi) ? value : hi);
}

/* Selects entry (key, kind): the kind is mapped to an id, and a new entry is started unless it is already current. */
extern "C" void FUN_00233178(DualEntryPane *self, int key, int kind)
{
  int id;
  switch (kind - 1) {
  case 6:
    id = 6;
    break;
  case 5:
    id = 0;
    break;
  case 4:
    id = 1;
    break;
  case 3:
    id = 2;
    break;
  case 2:
    id = 3;
    break;
  case 1:
    id = 4;
    break;
  case 0:
    id = 5;
    break;
  case -1:
  default:
    id = -1;
    break;
  }
  FUN_00233354(self);
  if (self->cur < 0) {
    self->cur = 0;
    self->key[0] = 0;
  }
  if (self->key[self->cur] == key && self->id[self->cur] == id)
    return;
  self->cur ^= 1; /* switch to the other entry */
  self->key[self->cur] = key;
  self->id[self->cur] = id;
  self->unk8c[self->cur] = DAT_003f35c0;
  self->unk94[self->cur] = DAT_003f35c4;
  self->unk9c[self->cur] = Clamp(DAT_003f35d0, DAT_003994b4, DAT_003994b8);
  self->unka4[self->cur] = 0;
}
