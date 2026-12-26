/* HSTMATCH module=hstp_trans_main.prx start=0x002ab9d0 end=0x002aba38 symbol=FUN_002ab9d0 lang=c++ helpers=FUN_002a9808@0x002a9808-0x002a9834 */
/* Reconstruction by an AI agent from the disassembly (helpers= places static FUN_002a9808); exact match verified; names and types await human review. */

struct GameSharingCtx {
  char pad0[0xc];
  int handle;
  char pad10[0x10];
  char buf[0x7400];
};

extern char DAT_002db95c[];
extern char DAT_002db930[];
extern char DAT_002db924[];
extern char DAT_002db90c[];
extern "C" int FUN_002c7528(int, char *, int);
extern "C" static void FUN_002a9808(...) { }

extern "C" void FUN_002ab9d0(GameSharingCtx *self)
{
  int ret = FUN_002c7528(self->handle, self->buf, 0x7400);
  if (ret != 0) {
    FUN_002a9808(DAT_002db95c, ret);
  }
  if (ret < 0) {
    FUN_002a9808(DAT_002db930, DAT_002db924, DAT_002db90c, 287);
    for (;;) {
    }
  }
}
