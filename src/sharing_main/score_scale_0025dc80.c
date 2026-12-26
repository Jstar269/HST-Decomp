/* HSTMATCH module=hstp_trans_main.prx start=0x0025dc80 end=0x0025df78 symbol=FUN_0025dc80 lang=c99 rodata=0x002dab90 */
/* Reconstruction by an AI agent: port of score_scale_0024da48.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern char DAT_003a481c[], DAT_003a4828[], DAT_003a4830[], DAT_003a483c[], DAT_003a4844[], DAT_003a4850[];
extern char DAT_003a4858[], DAT_003a4864[], DAT_003a4870[], DAT_003a487c[], DAT_003a4884[], DAT_003a488c[];
extern char DAT_003a4894[], DAT_003a489c[], DAT_003a48a4[], DAT_003a48b0[], DAT_003a48bc[], DAT_003a48c4[];
extern char DAT_003a48d0[], DAT_003a48d8[], DAT_003a48e0[];
extern float FUN_00066bb0(void *, const char *, int);
extern void FUN_0025db14(const char *, ...);

float FUN_0025dc80(void *cfg, int sets, int game, int score)
{
  float setMin = 0.0f;
  float setDiv = 0.0f;
  float win = 0.0f;
  float g;
  float k;
  float b;
  float result;

  switch (sets) {
  case 1:
    setMin = FUN_00066bb0(cfg, DAT_003a481c, 1);
    setDiv = FUN_00066bb0(cfg, DAT_003a4828, 1);
    break;
  case 3:
    setMin = FUN_00066bb0(cfg, DAT_003a4830, 1);
    setDiv = FUN_00066bb0(cfg, DAT_003a483c, 1);
    break;
  case 5:
    setMin = FUN_00066bb0(cfg, DAT_003a4844, 1);
    setDiv = FUN_00066bb0(cfg, DAT_003a4850, 1);
    break;
  }
  g = (float)game;
  switch (score) {
  case 0:
    win = FUN_00066bb0(cfg, DAT_003a4858, 1);
    break;
  case 1:
    win = FUN_00066bb0(cfg, DAT_003a4864, 1);
    break;
  case 2:
    win = FUN_00066bb0(cfg, DAT_003a4870, 1);
    break;
  case 3:
    win = FUN_00066bb0(cfg, DAT_003a487c, 1);
    break;
  case 4:
    win = FUN_00066bb0(cfg, DAT_003a4884, 1);
    break;
  case 5:
    win = FUN_00066bb0(cfg, DAT_003a488c, 1);
    break;
  }
  k = FUN_00066bb0(cfg, DAT_003a4894, 1);
  b = FUN_00066bb0(cfg, DAT_003a489c, 1);
  result = win * (b * (setDiv * (k + g * setMin)));
  FUN_0025db14(DAT_003a48a4, (double)g);
  FUN_0025db14(DAT_003a48b0, (double)setMin);
  FUN_0025db14(DAT_003a48bc, (double)k);
  FUN_0025db14(DAT_003a48c4, (double)setDiv);
  FUN_0025db14(DAT_003a48d0, (double)b);
  FUN_0025db14(DAT_003a48d8, (double)win);
  FUN_0025db14(DAT_003a48e0, (double)result);
  return result;
}
