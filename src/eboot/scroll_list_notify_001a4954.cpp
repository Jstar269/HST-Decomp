/* HSTMATCH module=EBOOT.BIN start=0x001a4954 end=0x001a4998 symbol=FUN_001a4954 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): KakManager type with its own list in place of a volatile count; exact match verified; names and types await human review. */
#include "hst/kak_manager.h"

extern "C" {
void FUN_001fedc4(int *row, int *top, int count, int visible, int step, int wrapped);
void FUN_001af8e4(KakPages *);
}

enum { VISIBLE_ROWS = 6 };

/* Moves the cursor of the prize list by `step` and brings the page up to date. */
extern "C" void FUN_001a4954(KakManager *self, int step)
{
    FUN_001fedc4(&self->unk2c0, &self->unk2c8, self->prizes.count, VISIBLE_ROWS, step, 0);
    FUN_001af8e4(&self->pages);
}
