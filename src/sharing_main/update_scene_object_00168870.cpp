/* HSTMATCH module=hstp_trans_main.prx start=0x00168870 end=0x00168a88 symbol=FUN_00168870 lang=c++ data=0x003859dc */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the same text as its twin src/eboot/update_scene_object_0015c2c8.cpp; exact match verified; names and types await human review. Data: its string literals are defined in place and placed with data=. */
#include "hst/types.h"
#include "hst/loadmes_obj.h"

extern "C" {
extern u8 DAT_003b7ebc;
extern u8 DAT_003eaad8;
extern int FUN_00000bcc(...);
extern void FUN_000143b0(...);
extern int FUN_00014934(...);
extern void FUN_000149a8(...);
extern void FUN_0001c684(void *, int, void *);
extern void FUN_0001c73c(void *);
extern LoadMesRes * FUN_000518d4(...);
extern void FUN_00051ad8(...);
extern void FUN_00051d38(LoadMesRes *, float);
extern void FUN_00166c04(...);
extern void FUN_001c16b4(void *, int);
}

/* Rebuild the background resource from the name in buf when it is missing or the cache says the name changed. */
static inline void Reload(LoadMesRes **slot, char *cache, char *buf, Float4 *v)
{
  LoadMesRes *res;

  if (*slot != 0) {
    if (FUN_00014934(cache,buf) == 0) return;
  }
  if (*slot != 0) {
    delete *slot;
    *slot = 0;
  }
  res = (LoadMesRes *)FUN_00000bcc(0x48);
  if (res != 0) {
    res = FUN_000518d4(res);
  }
  *slot = res;
  FUN_00051ad8(res,buf,0);
  FUN_00051d38(*slot,3000.0f);
  FUN_000149a8(cache,buf);
  v->x = 0;
  v->y = 0;
  v->z = 0;
  v->w = 1.0f;
}

/* Show special message n: log the message file, reload the background resource from the name "S_d%02d" (n == 0) or
   "S_u%02d" (n - 1) and optionally notify the DAT_003eaad8 object. */
extern "C" void FUN_00168870(LoadMesObj *self,int n,int notify)
{
  FUN_000143b0(self->nameBuf,"menu/loadmes/special/loadmes_s%02d.xb",n);
  FUN_0001c684(&DAT_003b7ebc,1,self->nameBuf);
  if (n == 0) {
    FUN_000143b0(self->nameBuf,"data/menu/loadmes/S_d%02d",n);
    Reload(&self->bg,self->bgCache,self->nameBuf,&self->bgParam);
  }
  else {
    FUN_000143b0(self->nameBuf,"data/menu/loadmes/S_u%02d",n + -1);
    Reload(&self->bg,self->bgCache,self->nameBuf,&self->bgParam);
  }
  FUN_00166c04(self);
  if (notify != 0) {
    FUN_001c16b4(&DAT_003eaad8,0);
  }
  FUN_0001c73c(&DAT_003b7ebc);
}
