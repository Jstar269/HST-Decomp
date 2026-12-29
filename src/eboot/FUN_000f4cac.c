/* HSTMATCH module=EBOOT.BIN start=0x000f4cac end=0x000f4cf0 symbol=FUN_000f4cac lang=c99 */
/* Clone of src/sharing_main/FUN_000fa3a0.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the paired source and destination sprites; exact match verified; names and types await human review. */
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

void FUN_000f4cac(Panel *self)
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
