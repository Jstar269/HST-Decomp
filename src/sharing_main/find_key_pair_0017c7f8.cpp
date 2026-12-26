/* HSTMATCH module=hstp_trans_main.prx start=0x0017c7f8 end=0x0017c8a4 symbol=FUN_0017c7f8 lang=c++ */
/* Clone of src/eboot/find_key_pair_001705ac.cpp (hstclone.py tag fm2od3): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. Matching idiom: the two count fields are volatile so their loads are re-evaluated at the bottom of each loop like retail. */
#pragma opt_strength_reduction off
struct Entry { int **data; volatile unsigned count; int pad; };
struct Obj { int f0; unsigned f4; unsigned f8; int fC; int f10; int f14; Entry *list; volatile unsigned count; };

extern "C" void FUN_0017c7f8(int unused, Obj *o, int key)
{
  unsigned foundInner = 0x7fffffff;
  unsigned foundOuter = 0x7fffffff;
  for (unsigned outer = 0; outer < o->count; outer++) {
    Entry *e = (Entry *)((char *)o->list + outer * 12);
    for (unsigned inner = 0; inner < e->count; inner++) {
      if (key == *e->data[inner]) {
        foundInner = inner;
        foundOuter = outer;
        goto found;
      }
    }
  }
found:
  if (foundInner != 0x7fffffff && foundOuter != 0x7fffffff) {
    o->f4 = foundInner;
    o->f8 = foundOuter;
  }
}
