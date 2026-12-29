/* HSTMATCH module=hstp_trans_main.prx start=0x001b1f64 end=0x001b1fa8 symbol=FUN_001b1f64 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): KakManager type with its own list in place of a volatile count; exact match verified; names and types await human review. */
#include "hst/kak_manager.h"

extern "C" {
void FUN_0020d594(int *row, int *top, int count, int visible, int step, int wrapped);
void FUN_001bd0cc(KakPages *);
}

enum { VISIBLE_ROWS = 9 };

/* Moves the cursor of the court list by `step` and brings the page up to date. */
extern "C" void FUN_001b1f64(KakManager *self, int step)
{
    FUN_0020d594(&self->unk2fc, &self->unk304, self->courts.count, VISIBLE_ROWS, step, 0);
    FUN_001bd0cc(&self->pages);
}
