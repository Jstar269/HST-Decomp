/* HSTMATCH module=EBOOT.BIN start=0x00154854 end=0x001548e0 symbol=FUN_00154854 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (EBOOT twin of Sharing 0x00160c0c); exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct LobbySelfAnimCmd {
  void *vt;
  int pad04;
  int arg08;
  int arg0c;
  unsigned char flag10;
};

extern "C" {
extern unsigned char DAT_003402f0;
extern char DAT_002dc440[];
extern char DAT_002dc93c[];
extern char DAT_002dc954[];
void FUN_0014d044(LobbyCtx *);
void FUN_0014fd94(const char *, ...);
void FUN_0028797c(LobbyObj *, int, int);
}

extern "C" void *FUN_00154854(LobbySelfAnimCmd *self, LobbyCtx *ctx)
{
  if (DAT_003402f0 != 0) {
    FUN_0014d044(ctx);
    FUN_0014fd94(DAT_002dc93c, self->arg08, self->arg0c,
                 self->flag10 ? DAT_002dc954 : DAT_002dc440);
  }
  if (ctx->obj != 0) {
    FUN_0028797c(ctx->obj, self->arg08, self->arg0c);
  }
  return 0;
}
