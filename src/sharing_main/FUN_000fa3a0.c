/* HSTMATCH module=hstp_trans_main.prx start=0x000fa3a0 end=0x000fa3e4 symbol=FUN_000fa3a0 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag p3), refined by hstperm.py random mutation from a generated candidate; corrected by an AI agent (Codex, gpt-6.3-astra): use the paired source and destination sprites; exact match verified; names and types await human review. */
#include "hst/entry_panel.h"

typedef struct {
  char pad00[0x160];
  EntrySprite *first;
  EntrySprite *second;
  EntrySprite *firstSource;
  EntrySprite *secondSource;
  char pad170[0x208 - 0x170];
  int firstFrame;
  int secondFrame;
} Panel;

void FUN_000fa3a0(Panel *self)
{
  int frame;
  EntrySprite *sprite;
  frame = self->firstSource->frame;
  sprite = self->first;
  sprite->frame = frame;
  sprite->baseFrame = frame;
  self->firstFrame = self->firstSource->frame;
  frame = self->secondSource->frame;
  sprite = self->second;
  sprite->frame = frame;
  sprite->baseFrame = frame;
  self->secondFrame = self->secondSource->frame;
}
