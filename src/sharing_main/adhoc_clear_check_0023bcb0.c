/* HSTMATCH module=hstp_trans_main.prx start=0x0023bcb0 end=0x0023be14 symbol=FUN_0023bcb0 lang=c99 */
/* Reconstruction by an AI agent: port of adhoc_clear_check_0022c1fc.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int undefined4;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned char u8;

struct Ent { char pad[0x20]; unsigned short f20; unsigned short f22; char pad2[0x1e]; u8 f42; };
struct Own { char pad[0x36]; short f36; short f38; short f3a; short f3c; };
struct LobbySaveData { char pad[0x3d00]; u8 npc[1024][20]; };

extern struct Own *FUN_0019f928(void);
extern int FUN_0019f8b8(void);
extern struct Ent *FUN_0019f7e0(int);
extern void FUN_00239f10(const char *, ...);
extern struct LobbySaveData *DAT_003ea8e8;
extern const char DAT_0039af44[];
extern const char DAT_0039afa8[];
extern const char DAT_0039b1e0[];
extern const char DAT_0039b20c[];
extern const char DAT_0039b234[];

undefined4 FUN_0023bcb0(int param_1)
{
  struct Own *own;
  struct Ent *e;
  undefined4 r;
  int i;
    unsigned short u;
    int v;

  r = 1;
  if (param_1 != 0) {
    own = FUN_0019f928();
  } else {
    own = 0;
  }
  for (i = FUN_0019f8b8() - 1; 0 <= i; i--) {
    e = FUN_0019f7e0(i);
        u = e->f20;
    if (!(u < 1024)) {
      FUN_00239f10(DAT_0039af44, DAT_0039b1e0, DAT_0039afa8, 598);
      for (;;) {
      }
    }
    v = e->f22;
    if (!(v < 20u)) {
      FUN_00239f10(DAT_0039af44, DAT_0039b20c, DAT_0039afa8, 599);
      for (;;) {
      }
    }
    if (e->f42 == 0) {
      continue;
    }
    if (own != 0 &&
        ((own->f36 == u && own->f38 == v) ||
         (own->f3a == u && own->f3c == v))) {
      continue;
    }
    const u8 *row = DAT_003ea8e8->npc[u];
    if (row[v] < 4) {
      FUN_00239f10(DAT_0039b234, u, v);
      r = 0;
      break;
    }
  }
  return r;
}
