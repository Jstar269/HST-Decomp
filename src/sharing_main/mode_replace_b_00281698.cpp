/* HSTMATCH module=hstp_trans_main.prx start=0x00281698 end=0x00281804 symbol=FUN_00281698 lang=c++ */
/* Reconstruction by an AI agent: port of mode_replace_b_002705fc.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_003a6fb8[];
extern const char DAT_003a6fe4[];
extern const char DAT_003a6ff0[];
extern "C" void FUN_00280834(const char *, ...);

#include "hst/types.h"
#include "hst/replace_screen.h"

extern "C" {
extern u8 DAT_003a6fb4;
extern u8 DAT_003a7054;
extern char DAT_003a6f98[];
extern char DAT_003b7ebc[];
extern int FUN_00000bcc(unsigned);
extern void FUN_0001c5f4(void *, const char *, ...);
extern void FUN_0001c73c(void *);
extern int FUN_00096fb0(int);
extern unsigned char FUN_00097110(u32, int, u32, int, int);
extern int FUN_0028a488(ReplaceScreen *, int);
extern u32 FUN_0028a85c(ReplaceScreen *, int);
}
/* Two views of the model for its virtual destructor (separate classes keep the two deletes apart). */
struct ModelA { virtual ~ModelA(); };
struct ModelB { virtual ~ModelB(); };

static inline ReplaceRec *RecAt(ReplaceVec *v, int i) { return &v->data[i]; }

/* Replace the screen's model with the one from record table recs3: load it, and drop it again if loading fails. */
extern "C" void FUN_00281698(ReplaceScreen *self)
{
  unsigned char loaded;
  int rec_off;
  int model;
  u32 model_arg;
  int *old;

  rec_off = FUN_0028a488(self,3);
  model = FUN_0028a85c(self,3);
  rec_off = rec_off + model * 4;
  if (self->unk180 < 0) {
    return;
  }
  {
    {
      void *dup;

      dup = &DAT_003a7054;
      FUN_0001c5f4(&DAT_003b7ebc,DAT_003a6f98,dup,dup,
                   RecAt(&self->recs3, rec_off)->id,&DAT_003a6fb4);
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
    loaded = FUN_00097110(model_arg,3,RecAt(&self->recs3, rec_off)->id,0,0);
    if (!loaded) { FUN_00280834(DAT_003a6fb8, DAT_003a6fe4, DAT_003a6ff0, 2114); for (;;) {} }
    if (!loaded && self->model) {
      delete (ModelB *)self->model;
      self->model = 0;
    }

    FUN_0001c73c(&DAT_003b7ebc);
  }
}
