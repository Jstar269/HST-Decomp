/* HSTMATCH module=hstp_trans_main.prx start=0x000c0484 end=0x000c053c symbol=FUN_000c0484 lang=c99 */
/* Reconstruction by an AI agent: port of game_start_begin_000bcf88.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_0037b7e4[];
extern const char DAT_0037b810[];
extern const char DAT_0037b818[];
extern void FUN_000bd6f0(const char *, ...);
#include "hst/member_session.h"

extern char DAT_0037bd20[];
extern int DAT_003e1e04;

extern int FUN_000c0fbc(int a, int b, unsigned short c, int d, int e);

enum { MODE_START = 11 };

void FUN_000c0484(MemberSession *self)
{
  int env;

  FUN_000bd6f0(DAT_0037bd20);
  self->prev_count = self->count;
  self->count = 0;
  self->mode = MODE_START;
  switch (self->mode) {
  case 4:
  case 8:
    env = DAT_003e1e04; /* environment object and its address +0x38 are passed */
    self->unk17c =
        FUN_000c0fbc(env, env + 0x38, self->unk10, 1444, 0) & 0xff;
    break;
  case 10:
    if (!(0)) { FUN_000bd6f0(DAT_0037b7e4, DAT_0037b810, DAT_0037b818, 313); for (;;) {} }
  }
}
