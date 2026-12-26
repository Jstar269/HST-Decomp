/* HSTMATCH module=EBOOT.BIN start=0x00049da4 end=0x00049e68 symbol=FUN_00049da4 lang=c++ */
/* Reconstruction by an AI agent: port of FUN_00049cb4.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Ent { char pad[48]; float x; float y; char pad2[8]; };
struct Src { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual Ent *v4(); };
struct Self { Src *src; int m4; int m8; int pad[2]; int m14; int m18; };
static inline Ent *RecordAt(Ent *base, int index)
{
    char *bytes = reinterpret_cast<char *>(base);
    bytes += index * sizeof(Ent);
    return reinterpret_cast<Ent *>(bytes);
}

extern "C" float FUN_00049da4(Self *s)
{
  if (s->m8 >= 0) {
    if (s->m18 >= 0) {
      Ent *e = s->src->v4();
      float a = 0.017453292f * -RecordAt(e, s->m14)->y;
      a *= 0.57f;
      return a;
    } else {
      Ent *e = s->src->v4();
      return 0.017453292f * -RecordAt(e, s->m14)->x;
    }
  }
  return 0.7853982f;
}
