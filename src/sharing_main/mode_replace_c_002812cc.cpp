/* HSTMATCH module=hstp_trans_main.prx start=0x002812cc end=0x00281530 symbol=FUN_002812cc lang=c++ */
/* Reconstruction by an AI agent: port of mode_replace_c_0027028c.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/replace_screen.h"

#define FACE_KIND 2 /* record kind that gets the face animation set up */

extern "C" {
extern u8 DAT_003a6f90;
extern u8 DAT_003a6fb4;
extern char DAT_003a6f98[];
extern char DAT_003a6ffc[];
extern char DAT_003a7018[];
extern char DAT_003a7028[];
extern const char DAT_003a6fb8[], DAT_003a6fe4[], DAT_003a6ff0[];
extern char DAT_003b7ebc[];
extern void FUN_00280834(const char *, ...);
extern int FUN_00000bcc(...);
extern void FUN_000143b0(char *, char *, ...);
extern void FUN_0001c5f4(...);
extern void FUN_0001c73c(...);
extern int FUN_00096fb0(...);
extern unsigned char FUN_00097110(...);
extern int FUN_0028a488(...);
extern u32 FUN_0028a85c(...);
extern void FUN_00057ff4(void *, int, char *, int, int);
extern void FUN_000587ac(void *, float, int, int);
extern void FUN_00059ba8(void *, float, int);
extern void FUN_00059ac0(void *, int, int);
extern void FUN_00059d68(void *, int);
}
/* Two views of the model for its virtual destructor (separate classes keep the two deletes apart). */
struct ModelA { virtual ~ModelA(); };
struct ModelB { virtual ~ModelB(); };

/* Model fields set while its animation is started. */
struct AnimModel {
  char pad00[0xc0];
  u8 unkc0;             /* 0xc0 */
  char padc1[3];
  float unkc4;          /* 0xc4 */
  char padc8[8];
  float unkd0;          /* 0xd0 */
};

static inline ReplaceRec *RecAt(ReplaceVec *v, int i) { return &v->data[i]; }

/* Replace the screen's model with the one from record table 2; for FACE_KIND records also load and start the face animation. */
extern "C" void FUN_002812cc(ReplaceScreen *self)
{
  char motion_name[256];
  char motion_path[256];
  int loaded;
  int rec_idx;
  int model;
  AnimModel *anim;
  int *old;

  rec_idx = FUN_0028a488(self,2);
  model = FUN_0028a85c(self,2);
  rec_idx = rec_idx + model * 4;
  if (self->unk180 < 0) {
    return;
  }
  {
    {
      void *dup;

      dup = &DAT_003a6f90;
      FUN_0001c5f4(&DAT_003b7ebc,DAT_003a6f98,dup,dup,
                   RecAt(&self->recs2, rec_idx)->id,&DAT_003a6fb4);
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
    loaded = FUN_00097110(model,2,RecAt(&self->recs2, rec_idx)->id,0,0);
    if (!loaded) {
      FUN_00280834(DAT_003a6fb8,DAT_003a6fe4,DAT_003a6ff0,2037);
      for (;;) {}
    }
    FUN_0001c73c(&DAT_003b7ebc);
    if (loaded == '\0') {
      old = (int *)self->model;
      if (old != (int *)0x0) {
        delete ((ModelB *)(old));
        self->model = 0;
      }
      return;
    }
    else if (RecAt(&self->recs2, rec_idx)->kind == FACE_KIND) {
      FUN_0001c5f4(&DAT_003b7ebc,DAT_003a6ffc,0);
      FUN_000143b0(motion_name,DAT_003a7018,0);
      FUN_000143b0(motion_path,DAT_003a7028,0,motion_name);
      FUN_00057ff4(self->model,0,motion_path,0,0);
      FUN_000587ac(self->model,0.0f,0,0);
      anim = (AnimModel *)self->model;
      FUN_00059ba8(anim,1.0f,-1);
      anim->unkc4 = 1.0f;
      anim = (AnimModel *)self->model;
      FUN_00059ac0(anim,1,-1);
      anim->unkc0 = 1;
      anim = (AnimModel *)self->model;
      FUN_00059d68(anim,-1);
      anim->unkd0 = anim->unkc4;
      FUN_0001c73c(&DAT_003b7ebc);
    }
  }
}
