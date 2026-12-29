/* HSTMATCH module=hstp_trans_main.prx start=0x001000c8 end=0x00100110 symbol=FUN_001000c8 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag p2), refined by hstperm.py random mutation from a generated candidate; corrected by an AI agent (Claude Code, claude-opus-5-6): the gauges and the entries are indexed in place of two walking pointers; exact match verified; names and types await human review. */
#include "hst/hud_scene.h"

/* Zeroes the entry and the values of every gauge that exists. */
void FUN_001000c8(HudScene *self)
{
  unsigned int i;

  for (i = 0; i < HUD_GAUGE_COUNT; i++) {
    HudGauge *gauge = self->gauges[i];
    if (gauge) {
      self->entries[i].unk0 = 0;
      gauge->unk60 = 0;
      self->entries[i].unk4 = 0;
      gauge->unk64 = 0;
      self->entries[i].unk8 = 0;
      gauge->value = 0.0f;
    }
  }
}
