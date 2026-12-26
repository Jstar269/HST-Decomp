/* HSTMATCH module=hstp_trans_main.prx start=0x000be418 end=0x000be47c symbol=FUN_000be418 lang=c++ */
/* Clone of src/eboot/copy_target_000bafd0.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Matching idiom: the callee FUN_002c7b50 takes four arguments and the incoming a2/a3 are forwarded untouched (Ghidra shows two),
   which keeps a2/a3 live so the six-byte memberwise copy loop takes t0/t1. */
struct Target { unsigned char id[6]; Target() {} };

struct Obj {
  char pad[0x16c];
  void *f16c;
};

extern "C" {
extern char DAT_0037baec[];
int FUN_002c7b50(void *a, void *b, int c, int d);
void FUN_000bd6f0(char *msg, int code);
}

extern "C" bool FUN_000be418(Obj *self, unsigned char *param_2, int p3, int p4)
{
  Target t;
  t = *(Target *)param_2;
  int r = FUN_002c7b50(self->f16c, &t, p3, p4);
  if (r < 0) {
    FUN_000bd6f0(DAT_0037baec, r);
    return 0;
  }
  return 1;
}
