/* HSTMATCH module=EBOOT.BIN start=0x000fa98c end=0x000fa9d4 symbol=FUN_000fa98c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag p2) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the gauges and the entries are indexed in place of two walking pointers; exact match verified; names and types await human review. */
#include "hst/hud_scene.h"

/* Zeroes the entry and the values of every gauge that exists. */
void FUN_000fa98c(HudScene *self)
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
