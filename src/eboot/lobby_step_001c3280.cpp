/* HSTMATCH module=EBOOT.BIN start=0x001c3280 end=0x001c352c symbol=FUN_001c3280 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (starting from wip/state_step_001c3280.c, lane dsn8); exact match verified; names and types await human review. */
#include "hst/lobby_step.h"

extern char DAT_002c0e20;
extern char DAT_002c0e1c;
extern char DAT_002c0e18;
extern int DAT_003415d4;
extern LobbyPanel *DAT_003415ac;
extern LobbyGame *DAT_0033b574;
extern int DAT_0034179c;
extern "C" {
int FUN_00190724(int);
void FUN_00103628(LobbyPanel *, int);
LobbyLabelSet *FUN_0018c9f4(int);
void FUN_00114168(LobbyPanel *, int, char *, int, int);
void FUN_0010b8cc(int *, int, int);
LobbySys *FUN_0022a930(void);
void FUN_001b3ea4(float, int *);
void FUN_001b4848(float, int *);
int FUN_001155c0(LobbyPanel *);
int FUN_001156d4(LobbyPanel *);
void FUN_001ca490(int);
void FUN_001ca480(int);
void FUN_002879e0(char *, int, int, int, int, float);
void FUN_001b46bc(int *);
void FUN_001cd3d0(int);
void FUN_001cd88c(LobbyStepState *, int, int);
}

extern "C" void FUN_001c3280(LobbyStepState *s)
{
  if (s->active == 0) {
    s->wait = 0;
    s->confirmed = 0;
  }
  if (s->wait > 0) {
    s->wait = s->wait - 1;
    if (s->wait <= 0) {
      if (s->mode == 1) {
        FUN_001ca490(s->screen);
      } else if (s->mode == 3) {
        FUN_001ca480(s->screen);
      } else if (s->hasBack != 0) {
        FUN_002879e0(DAT_0033b574->sub, 0, 15, 0, 0, -1.0f);
        FUN_001b46bc(&DAT_0034179c);
      }
      FUN_001cd3d0(s->screen);
      FUN_001cd88c(s, 0, 1);
    }
    return;
  }
  if (s->mode == 2) {
    if (s->confirmed == 0 && FUN_00190724(DAT_003415d4) != 0) {
      char *name;
      LobbyLabelSet *set;
      FUN_00103628(DAT_003415ac, 1);
      set = FUN_0018c9f4(0x11);
      if (set->hasEntry == 0)
        name = &DAT_002c0e20;
      else if (set->head->count < 9)
        name = &DAT_002c0e1c;
      else if (set->list->size < 3)
        name = &DAT_002c0e18;
      else
        name = set->list->node->text;
      FUN_00114168(DAT_003415ac, 1, name, 0, 0);
      FUN_0010b8cc(*DAT_003415ac->buttons, 1, 0);
      s->confirmed = 1;
    }
  }
  if (s->confirmed != 0) {
    if (FUN_001155c0(DAT_003415ac) != 0) {
      FUN_00103628(DAT_003415ac, 1);
      if (FUN_001156d4(DAT_003415ac) == 0)
        s->mode = 3;
      else
        s->mode = 0;
      s->confirmed = 0;
    }
  } else {
    if (FUN_00190724(DAT_003415d4) != 0) {
      FUN_00103628(DAT_003415ac, 1);
      s->wait = 6;
      if (s->mode != 0) {
        FUN_001b3ea4(0.1f, &DAT_0034179c);
        FUN_001b4848(0.1f, &DAT_0034179c);
      } else {
        FUN_0022a930()->flag = 0;
      }
    }
  }
}
