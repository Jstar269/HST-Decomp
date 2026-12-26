/* HSTMATCH module=hstp_trans_main.prx start=0x00281530 end=0x00281698 symbol=FUN_00281530 lang=c++ */
/* Reconstruction by an AI agent: port of mode_replace_002704c0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern "C" char DAT_003a6fe4[], DAT_003a6ff0[];
extern "C" void FUN_00280834(const char *, ...);

#include "hst/types.h"
#include "hst/replace_screen.h"

extern "C" {
extern u8 DAT_003a6fb4;
extern u8 DAT_003a704c;
extern char DAT_003a6f98[];
extern char DAT_003a6fb8[], DAT_003b7ebc[];
extern int FUN_00000bcc(...);
extern void FUN_0001c5f4(...);
extern void FUN_0001c73c(...);
extern int FUN_00096fb0(...);
extern unsigned char FUN_00097110(...);
extern int FUN_0028a488(...);
extern u32 FUN_0028a85c(...);
}
/* Two views of the model for its virtual destructor (separate classes keep the two deletes apart). */
struct ModelA { virtual ~ModelA(); };
struct ModelB { virtual ~ModelB(); };

/* Replace the screen's model with the one from record table recs1: load it, and drop it again if loading fails. */
extern "C" void FUN_00281530(ReplaceScreen *self)
{
  int loaded;
  int rec_off;
  int model;
  u32 model_arg;
  int *old;
  
  rec_off = FUN_0028a488(self,1);
  model = FUN_0028a85c(self,1);
  rec_off = rec_off + model * 4;
  if (self->unk180 < 0) {
    return;
  }
  {
    unsigned offset = rec_off * sizeof(ReplaceRec);
    {
      void *dup;

      dup = &DAT_003a704c;
      FUN_0001c5f4(&DAT_003b7ebc,DAT_003a6f98,dup,dup,
                   ((ReplaceRec *)((char *)self->recs1.data + offset))->id,&DAT_003a6fb4);
    }
    old = (int *)self->model;
    if (old != (int *)0x0) {
      delete ((ModelA *)(old));
      self->model = 0;
    }
    model = FUN_00000bcc(REPLACE_MODEL_SIZE);
    if (model != 0) {
      model = FUN_00096fb0(model);
    }
    self->model = (void *)model;
    model_arg = model;
    loaded = FUN_00097110(model_arg,1,((ReplaceRec *)((char *)self->recs1.data + offset))->id,0,0);
    if (!loaded) {
        FUN_00280834(DAT_003a6fb8, DAT_003a6fe4, DAT_003a6ff0, 2084);
        for (;;) {}
    }
    FUN_0001c73c(&DAT_003b7ebc);
    if ((loaded == '\0') && (old = (int *)self->model, old != (int *)0x0)) {
      delete ((ModelB *)(old));
      self->model = 0;
    }
  }
}
