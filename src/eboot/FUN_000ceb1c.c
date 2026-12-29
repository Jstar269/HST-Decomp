/* HSTMATCH module=EBOOT.BIN start=0x000ceb1c end=0x000cec2c symbol=FUN_000ceb1c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use the embedded model and its animation fields; exact match verified; names and types await human review. */
typedef struct {
  char pad00[0x80];
  float unk80;
  char pad84[0xc4 - 0x84];
  float speed;
  char padc8[8];
  float step;
  char padd4[0x104 - 0xd4];
  float unk104;
} Model;

typedef struct {
  char pad00[0x3c];
  unsigned char active;
  char pad3d[3];
  Model model;
} Effect;

extern float DAT_0033876C;
extern float DAT_00338760[];
extern void FUN_00058fc0(void *p, int a);
extern void FUN_0005f110(void *p, float v);
extern void FUN_00059084(void *p, int a);
extern void FUN_000550c8(void *p, float *v);
extern void FUN_00059174(void *p);
extern void FUN_0005f0d8(void *p);

void FUN_000ceb1c(Effect *self)
{
  float *v;
  float buf[4];
  Model *ctl;
  int none = -1;

  if (DAT_0033876C > 0.0f) v = DAT_00338760;
  else v = 0;
  if (v != 0) {
    if (self->active == 0) {
      ctl = &self->model;
      FUN_00058fc0(ctl, none);
      FUN_0005f110(ctl, 0.0f);
      self->model.step = 0.0f;
      FUN_00059084(ctl, -1);
      self->model.step = self->model.speed;
    }
    buf[0] = v[0];
    buf[1] = v[1];
    buf[2] = v[2];
    buf[3] = v[3];
    buf[1] = v[1] - 0.099999994f;
    FUN_000550c8(&self->model, buf);
    self->active = 1;
  } else {
    self->active = 0;
  }
  if (self->active != 0) {
    ctl = &self->model;
    FUN_00059174(ctl);
    FUN_0005f0d8(ctl);
    self->model.unk80 = self->model.unk104;
  }
}
