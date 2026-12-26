/* HSTMATCH module=hstp_trans_main.prx start=0x001d9d14 end=0x001d9e2c symbol=FUN_001d9d14 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

extern "C" {
extern char DAT_00391f58[];
extern char DAT_0039287c[];
extern char DAT_00391fac[];
extern char DAT_00392884[];
void FUN_001d0468(const char *, const char *, const char *, int);
int FUN_00298b5c(void *);
int FUN_00014a40(int);
int FUN_0000d644(const char *);
void FUN_000143b0(void *, const char *, int, int, const char *);
void FUN_000149a8(void *, const char *);
}

extern "C" void FUN_001d9d14(void *self, void *out, LobbyObj *obj, int sub_index, const char *suffix)
{
  char *p;
  int event_num;
  int name;

  (void)self;
  if (obj == 0) {
    FUN_001d0468(DAT_00391f58, DAT_0039287c, DAT_00391fac, 5274);
    for (;;) {
    }
  }
  if (obj->v11() == 1) {
    name = FUN_00298b5c(obj);
    event_num = -1;
    if (name != 0) {
      p = (char *)(name + FUN_00014a40(name));
      p--;
      while (*p >= '0' && *p <= '9') p--;
      if (p != 0) event_num = FUN_0000d644(p + 1);
    }
    FUN_000143b0(out, DAT_00392884, event_num, sub_index, suffix);
  } else {
    FUN_000149a8(out, suffix);
  }
}
