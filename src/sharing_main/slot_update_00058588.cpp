/* HSTMATCH module=hstp_trans_main.prx start=0x00058588 end=0x0005875c symbol=FUN_00058588 lang=c++ */
/* Clone of src/eboot/slot_update_00057934.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
extern "C" void FUN_00059b34(void *, int, float);
extern "C" void FUN_00058b84(void *, int);

struct Slot_00058588 {
  int id;                    // 0x00
  unsigned int *entry;       // 0x04
  char unknown_08[0x10];
  float value;               // 0x18
  char unknown_1c[0x18];
};
struct Ctx_00058588 {
  char unknown_000[0xe0];
  unsigned int **table;      // 0xe0
  unsigned int count;        // 0xe4
  char unknown_0e8[8];
  Slot_00058588 slots[2];    // 0xf0, stride 0x34
  int lo;                    // 0x158
  int hi;                    // 0x15c
  char unknown_160[0x20];
  int unknown_180;
};

inline const int &Min(const int &a, const int &b) { return a < b ? a : b; }
inline const int &Max(const int &a, const int &b) { return a < b ? b : a; }

extern "C" int FUN_00058588(Ctx_00058588 *c, int id0, float f0, int id1, float f1)
{
  int ids[2] = {id0, id1};
  float vals[2] = {f0, f1};
  int changed = 0;
  for (int i = 0; i < 2; i++) {
    int id = ids[i];
    if (id != 0x7fff) {
      Slot_00058588 *s = &c->slots[i];
      if (s->id != id) {
        s->id = id;
        if (id >= 0 && (unsigned)id < c->count)
          s->entry = c->table[id];
        else
          s->entry = 0;
        FUN_00059b34(c, i, 0.0f);
        changed = 1;
        s->value = vals[i];
      }
    }
  }
  if (changed) {
    c->lo = 0;
    c->hi = 0;
    for (int j = 0; j < sizeof(c->slots) / sizeof(c->slots[0]); j++) {
      if (c->slots[j].entry != 0) {
        c->lo = Min(j, c->lo);
        c->hi = Max(c->hi, j);
      }
    }
    FUN_00058b84(c, c->unknown_180);
  }
  return changed;
}
