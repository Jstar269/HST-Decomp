/* HSTMATCH module=hstp_trans_main.prx start=0x0023b520 end=0x0023b684 symbol=FUN_0023b520 lang=c++ */
/* Reconstruction by an AI agent: port of apply_values_0022bc14.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

extern "C" {
extern const char DAT_0039af44[];
extern const char DAT_0039afa8[];
extern const char DAT_0039aff4[];
void FUN_00239f10(const char *, ...);
int FUN_0023af3c(int, int);
void FUN_0023a8c8(int, int, int);
void FUN_0023b684(int);
}

extern "C" int FUN_0023b520(int param_1, int param_2, int param_3)
{
  int neq2;
  int neq3;

  if (!(0 <= param_1 && param_1 <= 1024)) {
    FUN_00239f10(DAT_0039af44, DAT_0039aff4, DAT_0039afa8, 350);
    for (;;) {
    }
  }
  neq2 = (param_2 != FUN_0023af3c(param_1, 0x16));
  neq3 = (param_3 != FUN_0023af3c(param_1, 1));
  if (neq2) {
    if (!(0 <= param_1 && param_1 <= 1024)) {
      FUN_00239f10(DAT_0039af44, DAT_0039aff4, DAT_0039afa8, 342);
      for (;;) {
      }
    }
    FUN_0023a8c8(param_1, 0, 0);
    FUN_0023a8c8(param_1, 2, 0);
    FUN_0023a8c8(param_1, 0xd, 0);
    FUN_0023b684(param_1);
    FUN_0023a8c8(param_1, 0x16, param_2);
    FUN_0023a8c8(param_1, 1, param_3);
  } else if (neq3) {
    FUN_0023b684(param_1);
    FUN_0023a8c8(param_1, 1, param_3);
  }
  return neq3;
}
