/* HSTMATCH module=EBOOT.BIN start=0x001a4998 end=0x001a49dc symbol=FUN_001a4998 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): KakManager type with its own list in place of a volatile count; exact match verified; names and types await human review. */
#include "hst/kak_manager.h"

extern "C" {
void FUN_001fedc4(int *row, int *top, int count, int visible, int step, int wrapped);
void FUN_001af9f4(KakPages *);
}

enum { VISIBLE_ROWS = 9 };

/* Moves the cursor of the court list by `step` and brings the page up to date. */
extern "C" void FUN_001a4998(KakManager *self, int step)
{
    FUN_001fedc4(&self->unk2fc, &self->unk304, self->courts.count, VISIBLE_ROWS, step, 0);
    FUN_001af9f4(&self->pages);
}
