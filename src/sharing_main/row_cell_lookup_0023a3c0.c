/* HSTMATCH module=hstp_trans_main.prx start=0x0023a3c0 end=0x0023a4d4 symbol=FUN_0023a3c0 lang=c99 */
/* Reconstruction by an AI agent: port of row_cell_lookup_0022abdc.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
typedef struct S { char pad[0x3d00]; unsigned char tab[1][20]; } S;
extern S *DAT_003ea8e8;
extern const char DAT_0039af44[];
extern const char DAT_0039afa8[];
extern const char DAT_0039aff4[];
extern const char DAT_0039b0b0[];
extern void FUN_00239f10(const char *, ...);
extern int FUN_0023a058(int, int);

unsigned char FUN_0023a3c0(int param_1, int param_2, int *param_3)
{
  int v;
  unsigned char r;

  if (!(0 <= param_1 && param_1 <= 1024)) {
    FUN_00239f10(DAT_0039af44, DAT_0039aff4, DAT_0039afa8, 169);
    for (;;) {
    }
  }
  if (!(0 <= param_2 && param_2 < 5)) {
    FUN_00239f10(DAT_0039af44, DAT_0039b0b0, DAT_0039afa8, 170);
    for (;;) {
    }
  }
  v = FUN_0023a058(param_1, param_2);
  if (param_3 != 0) {
    *param_3 = v;
  }
  if (v == 1) {
    int i = param_2 + 15;
    r = DAT_003ea8e8->tab[param_1][i];
  }
  else {
    int j = param_2 + 5;
    r = DAT_003ea8e8->tab[param_1][j];
  }
  return r;
}
