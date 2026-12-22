/* HSTMATCH module=hstp_trans_main.prx start=0x001d160c end=0x001d18b8 symbol=FUN_001d160c lang=c++ */
/* Clone of src/eboot/lobby_step_001c3280.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Hand-written reconstruction from the disassembly (starting from wip/state_step_001d160c.c, lane dsn8); exact match verified; names and types await human review. */
#include "hst/lobby_step.h"

extern char DAT_002d10d4;
extern char DAT_002d10d0;
extern char DAT_002d10cc;
extern int DAT_003ea914;
extern LobbyPanel *DAT_003ea8ec;
extern LobbyGame *DAT_003e48b4;
extern int DAT_003eaad8;
extern "C" {
int FUN_0019cf34(int);
void FUN_00108f54(LobbyPanel *, int);
LobbyLabelSet *FUN_001991d4(int);
void FUN_0011e940(LobbyPanel *, int, char *, int, int);
void FUN_00111aa4(int *, int, int);
LobbySys *FUN_00239ea4(void);
void FUN_001c2130(float, int *);
void FUN_001c28a4(float, int *);
int FUN_001204dc(LobbyPanel *);
int FUN_001205f0(LobbyPanel *);
void FUN_001d8a00(int);
void FUN_001d89f0(int);
void FUN_00299114(char *, int, int, int, int, float);
void FUN_001c26e0(int *);
void FUN_001dbaac(int);
void FUN_001dbf68(LobbyStepState *, int, int);
}

extern "C" void FUN_001d160c(LobbyStepState *s)
{
  if (s->active == 0) {
    s->wait = 0;
    s->confirmed = 0;
  }
  if (s->wait > 0) {
    s->wait = s->wait - 1;
    if (s->wait <= 0) {
      if (s->mode == 1) {
        FUN_001d8a00(s->screen);
      } else if (s->mode == 3) {
        FUN_001d89f0(s->screen);
      } else if (s->hasBack != 0) {
        FUN_00299114(DAT_003e48b4->sub, 0, 15, 0, 0, -1.0f);
        FUN_001c26e0(&DAT_003eaad8);
      }
      FUN_001dbaac(s->screen);
      FUN_001dbf68(s, 0, 1);
    }
    return;
  }
  if (s->mode == 2) {
    if (s->confirmed == 0 && FUN_0019cf34(DAT_003ea914) != 0) {
      char *name;
      LobbyLabelSet *set;
      FUN_00108f54(DAT_003ea8ec, 1);
      set = FUN_001991d4(0x11);
      if (set->hasEntry == 0)
        name = &DAT_002d10d4;
      else if (set->head->count < 9)
        name = &DAT_002d10d0;
      else if (set->list->size < 3)
        name = &DAT_002d10cc;
      else
        name = set->list->node->text;
      FUN_0011e940(DAT_003ea8ec, 1, name, 0, 0);
      FUN_00111aa4(*DAT_003ea8ec->buttons, 1, 0);
      s->confirmed = 1;
    }
  }
  if (s->confirmed != 0) {
    if (FUN_001204dc(DAT_003ea8ec) != 0) {
      FUN_00108f54(DAT_003ea8ec, 1);
      if (FUN_001205f0(DAT_003ea8ec) == 0)
        s->mode = 3;
      else
        s->mode = 0;
      s->confirmed = 0;
    }
  } else {
    if (FUN_0019cf34(DAT_003ea914) != 0) {
      FUN_00108f54(DAT_003ea8ec, 1);
      s->wait = 6;
      if (s->mode != 0) {
        FUN_001c2130(0.1f, &DAT_003eaad8);
        FUN_001c28a4(0.1f, &DAT_003eaad8);
      } else {
        FUN_00239ea4()->flag = 0;
      }
    }
  }
}
