/* HSTMATCH module=hstp_trans_main.prx start=0x001fcd94 end=0x001fd110 symbol=FUN_001fcd94 lang=c++ */
/* Clone of src/eboot/dtor_slots_001ee998.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag fm10, wip draft) corrected by an AI agent: types, delete/if nesting, bool helper, camera struct, DAT_ extern arrays; exact match verified; names and types await human review. */
/* matching idiom: the four repeated `p != 0` tests per member destructor (inlined nested member dtors) and the bool helper with if/else assignment. */
typedef unsigned int undefined4;
struct VC { virtual ~VC(); };

extern char DAT_003b7ebc[];
extern char DAT_003b27ac[];
extern char DAT_003b27c8[];
extern char DAT_003b27dc[];
extern char DAT_003b0388[];
extern char DAT_003eb0cb;
extern char DAT_003eb0b5;
extern char DAT_003eb0b6;
struct Sub { char pad[0x60]; float f60; float f64; };
struct Cam { int pad0; Sub **sub; char pad2[0x6c]; float f74; float f78; };
extern Cam *DAT_003ea8ec;

extern "C" void FUN_0001c73c(void *);
extern "C" void FUN_0020139c(...);
extern "C" void FUN_0022869c(void *, int);
extern "C" void FUN_00225bc8(void *, int);
extern "C" void FUN_001a0920(...);
extern "C" void FUN_002bcf08(...);
extern "C" void FUN_000550a0(...);
extern "C" void FUN_00000788(...);
extern "C" void FUN_0006778c(...);
extern "C" void FUN_000658cc(...);
extern "C" void FUN_0001ed28(...);
extern "C" void FUN_00000a00(...);
extern "C" void FUN_001fcc78(...);
extern "C" void FUN_001fcce8(...);

static inline bool Pred(unsigned *p)
{
  bool r;
  if (p[0x205f] == 1 && p[0x205e] == 1)
    r = true;
  else
    r = false;
  return r;
}

extern "C" undefined4 *FUN_001fcd94(undefined4 *param_1, short param_2)
{
  undefined4 *puVar3;

  if (param_1 != (undefined4 *)0x0) {
    *param_1 = (undefined4)DAT_003b27ac;
    param_1[0xf] = (undefined4)DAT_003b27c8;
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0020139c(param_1);
    if (param_1[0x161] != 0) {
      delete (VC *)param_1[0x161];
      param_1[0x161] = 0;
    }
    if (param_1[0x159] != 0) {
      FUN_0022869c((void *)param_1[0x159], 1);
      param_1[0x159] = 0;
    }
    if (param_1[0x158] != 0) {
      FUN_00225bc8((void *)param_1[0x158], 1);
      param_1[0x158] = 0;
    }
    FUN_001a0920();
    if (Pred(param_1))
      DAT_003eb0cb = 1;
    else
      DAT_003eb0cb = 0;
    DAT_003eb0b5 = 0xff;
    DAT_003eb0b6 = 0xff;
    {
      Cam *c = DAT_003ea8ec;
      if (c != 0) {
        c->f74 = 1.0f;
        c->f78 = 1.0f;
        Cam *d = DAT_003ea8ec;
        (*d->sub)->f60 = 240.0f;
        (*d->sub)->f64 = 136.0f;
      }
    }
    FUN_002bcf08();
    puVar3 = param_1 + 0x2061;
    if (puVar3 != 0 && puVar3 != 0) {
      FUN_000550a0(puVar3, 0);
    }
    FUN_00000788(param_1 + 0x1ddb, FUN_001fcc78, 0x14, 0x80);
    FUN_00000788(param_1 + 0x4db, FUN_001fcc78, 0x14, 0x500);
    FUN_00000788(param_1 + 0x43f, FUN_001fcce8, 0xe4, 2);
    if (param_1 + 0x433 != 0) {
      param_1[0x433] = (undefined4)DAT_003b0388;
      if (param_1 + 0x43b != 0 && param_1 + 0x43b != 0 && param_1 + 0x43b != 0 && param_1 + 0x43b != 0) {
        FUN_0006778c(param_1 + 0x43b, 0);
      }
      if (param_1 + 0x437 != 0 && param_1 + 0x437 != 0 && param_1 + 0x437 != 0 && param_1 + 0x437 != 0) {
        FUN_0006778c(param_1 + 0x437, 0);
      }
      FUN_000658cc(param_1 + 0x433, 0);
    }
    if (param_1 + 0x415 != 0) {
      param_1[0x415] = (undefined4)DAT_003b0388;
      if (param_1 + 0x41d != 0 && param_1 + 0x41d != 0 && param_1 + 0x41d != 0 && param_1 + 0x41d != 0) {
        FUN_0006778c(param_1 + 0x41d, 0);
      }
      if (param_1 + 0x419 != 0 && param_1 + 0x419 != 0 && param_1 + 0x419 != 0 && param_1 + 0x419 != 0) {
        FUN_0006778c(param_1 + 0x419, 0);
      }
      FUN_000658cc(param_1 + 0x415, 0);
    }
    if (param_1 + 0x17e != 0) {
      param_1[0x17e] = (undefined4)DAT_003b0388;
      if (param_1 + 0x186 != 0 && param_1 + 0x186 != 0 && param_1 + 0x186 != 0 && param_1 + 0x186 != 0) {
        FUN_0006778c(param_1 + 0x186, 0);
      }
      if (param_1 + 0x182 != 0 && param_1 + 0x182 != 0 && param_1 + 0x182 != 0 && param_1 + 0x182 != 0) {
        FUN_0006778c(param_1 + 0x182, 0);
      }
      FUN_000658cc(param_1 + 0x17e, 0);
    }
    if (param_1 + 0xf != 0) {
      param_1[0xf] = (undefined4)DAT_003b27dc;
    }
    FUN_0001ed28(param_1, 0);
    if (0 < param_2) {
      FUN_00000a00(param_1);
    }
  }
  return param_1;
}
// near miss from lane fm10 (unreviewed)
