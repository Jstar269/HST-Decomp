/* HSTMATCH module=hstp_trans_main.prx start=0x002babb8 end=0x002baca8 symbol=FUN_002babb8 lang=c++ */
/* Clone of src/eboot/refresh_target_value_002ab3fc.cpp (hstclone.py tag s10170049g1r1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the page is typed once in a shared header; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/vshistory_parts.h"

/* View of the page-3 object (page 3 is the 0x3138-byte part of the VS-history screen). */
extern "C" {
extern char DAT_003eaad8;
void FUN_002b8778(Page3 *);
void FUN_001bfc3c(char *, int);
void FUN_00111aa4(HistoryWidget *, int, int);
void FUN_002ba93c(Page3 *);
void FUN_00108a2c(Page3 *);
}

/* Re-read the page state: play the change cue, mirror the value into the target and enable it by row count. */
extern "C" void FUN_002babb8(Page3 *page)
{
  int old_30cc = page->unk30cc;
  int old_30c8 = page->unk30c8;
  FUN_002b8778(page);
  if (old_30cc != page->unk30cc || old_30c8 != page->unk30c8) {
    FUN_001bfc3c(&DAT_003eaad8, 1);
    if (old_30c8 != page->unk30c8) FUN_00111aa4(page->selector, page->unk30c8, 0);
  }
  page->scroll->value = (float)page->unk30cc;
  unsigned char row = (page->side_flag != 0) ^ 1;
  int enable = 1;
  if (page->rows[row].count > 5) {
    if (page->unk30c5 == 0) enable = 0;
  }
  page->scroll->m1(enable);
  FUN_002ba93c(page);
  FUN_00108a2c(page);
}
