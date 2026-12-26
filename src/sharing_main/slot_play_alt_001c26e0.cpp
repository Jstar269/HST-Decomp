/* HSTMATCH module=hstp_trans_main.prx start=0x001c26e0 end=0x001c2834 symbol=FUN_001c26e0 lang=c++ */
/* Reconstruction by an AI agent: port of slot_play_alt_001b46bc.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Obj {
  int slot[0x1da];
  char pad[0x7c4 - 0x1da * 4];
  int handle;
  int idx;
};

struct Obj2 {
  int slot[0x1da];
  char pad[0x7c4 - 0x1da * 4];
  int handle;
  int idx;
};

struct Wrap {
  Obj *o;
};

extern "C" {
extern float DAT_0038ca8c[];
extern const char DAT_00390e3c[];
extern const char DAT_00390e78[];
extern const char DAT_003912c0[];
void FUN_000637c8(int, int);
int FUN_000636ac(int, int);
int FUN_00063930(int);
void FUN_00063960(int, int, int);
void FUN_001bd5cc(const char *, ...);
}

static inline int HasSlot(Obj *o)
{
  int ok = o->idx < 0x1da;
  if (!ok)
    return ok;
  return o->slot[o->idx] != 0;
}

extern "C" void FUN_001c26e0(Wrap *w)
{
  Obj *o = w->o;
  if (HasSlot(o) && o->handle >= 0) {
    FUN_000637c8(o->slot[((Obj2 *)o)->idx], o->handle);
    o->handle = -1;
  }
  if (HasSlot(o)) {
    int idx = o->idx;
    o->handle = FUN_000636ac(o->slot[idx], 0);
    if (!((unsigned int)idx < 0x1da)) {
      FUN_001bd5cc(DAT_00390e3c, DAT_003912c0, DAT_00390e78, 3646);
      for (;;) {
      }
    }
    float vol = DAT_0038ca8c[idx];
    int ok;
    if (o->handle < 0 || FUN_00063930(o->handle) == 0) {
      o->handle = -1;
      ok = 0;
    } else {
      ok = 1;
    }
    if (ok) {
      int iv = (int)(vol * 128.0f);
      FUN_00063960(o->handle, iv, iv);
    }
  }
}
