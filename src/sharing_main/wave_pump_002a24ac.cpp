/* HSTMATCH module=hstp_trans_main.prx start=0x002a24ac end=0x002a2670 symbol=FUN_002a24ac lang=c++ helpers=FUN_002a130c@0x002a130c-0x002a1338 */
/* Clone of src/eboot/wave_pump_00290da4.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (same-file static log stub FUN_002a130c defined in front and placed at its own retail address by helpers=); exact match verified; names and types await human review. */
struct Pump {
  char pad[0xd4];
  void *buf[2];
  unsigned size;
  unsigned cur;
};
extern "C" {
extern unsigned char DAT_003f3b3c;
extern int DAT_003f3b40;
extern int DAT_003f3b44;
extern char DAT_003a873c[];
extern char DAT_003a8768[];
extern char DAT_003a879c[];
extern char DAT_003a87c8[];
extern void FUN_000114c0(void *, int, unsigned);
extern int FUN_00062478(int, int, int, void *);
extern int FUN_000625a0(int);
static void FUN_002a130c(...)
{
}
extern void FUN_002c76f8(int);
extern void FUN_002c7750(int);
extern int FUN_002c7818();
extern int FUN_002c7c50(Pump *, void *);
extern int FUN_002c7c60(Pump *);

static inline bool Flag() { return DAT_003f3b3c != 0; }
static inline bool Idle() { return Flag() ^ true; }

int FUN_002a24ac(Pump *self)
{
  int r;
  for (;;) {
    if (!Idle()) break;
    r = FUN_002c7c60(self);
    if (r < 0) {
      FUN_002a130c(DAT_003a8768, r);
      break;
    }
    if (r == 2) break;
    r = FUN_002c7c50(self, self->buf[self->cur]);
    if (r != -0x7f9e9ff4) {
      if (r < 0) {
        FUN_002a130c(DAT_003a879c, r);
        break;
      }
      if (r == 0) {
        r = FUN_00062478(0, DAT_003f3b40, DAT_003f3b44, self->buf[self->cur]);
        if (r < 0) {
          FUN_002a130c(DAT_003a87c8, r);
        }
        self->cur = (self->cur + 1) & 1;
      }
    }
    r = FUN_002c7818();
    if (r < 0) {
      FUN_002a130c(DAT_003a873c, r);
      break;
    }
  }
  FUN_000114c0(self->buf[self->cur], 0, self->size);
  r = FUN_00062478(0, 0, 0, self->buf[self->cur]);
  if (r < 0) {
    FUN_002a130c(DAT_003a87c8, r);
  }
  self->cur = (self->cur + 1) & 1;
  while (FUN_000625a0(0) != 0) {
    FUN_002c76f8(1000);
  }
  FUN_002c7750(0);
  return 0;
}
}
