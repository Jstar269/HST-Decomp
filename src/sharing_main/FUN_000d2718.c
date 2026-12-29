/* HSTMATCH module=hstp_trans_main.prx start=0x000d2718 end=0x000d2828 symbol=FUN_000d2718 lang=c99 */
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

extern float DAT_003e1aac;
extern float DAT_003e1aa0[];
extern void FUN_00059ca4(void *p, int a);
extern void FUN_0005ff00(void *p, float v);
extern void FUN_00059d68(void *p, int a);
extern void FUN_00055be8(void *p, float *v);
extern void FUN_00059e58(void *p);
extern void FUN_0005fec8(void *p);

void FUN_000d2718(Effect *self)
{
  float *v;
  float buf[4];
  Model *ctl;
  int none = -1;

  if (DAT_003e1aac > 0.0f) v = DAT_003e1aa0;
  else v = 0;
  if (v != 0) {
    if (self->active == 0) {
      ctl = &self->model;
      FUN_00059ca4(ctl, none);
      FUN_0005ff00(ctl, 0.0f);
      self->model.step = 0.0f;
      FUN_00059d68(ctl, -1);
      self->model.step = self->model.speed;
    }
    buf[0] = v[0];
    buf[1] = v[1];
    buf[2] = v[2];
    buf[3] = v[3];
    buf[1] = v[1] - 0.099999994f;
    FUN_00055be8(&self->model, buf);
    self->active = 1;
  } else {
    self->active = 0;
  }
  if (self->active != 0) {
    ctl = &self->model;
    FUN_00059e58(ctl);
    FUN_0005fec8(ctl);
    self->model.unk80 = self->model.unk104;
  }
}
