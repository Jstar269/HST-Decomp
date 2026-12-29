/* HSTMATCH module=hstp_trans_main.prx start=0x00049cb4 end=0x00049da8 symbol=FUN_00049cb4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): typed the entries as an array and named the conversion to radians; exact match verified; names and types await human review. */
extern "C" {
extern void FUN_000495f8(...);
extern const char DAT_00375fa4[], DAT_00375ff4[], DAT_00375fe0[];
}
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_000495f8(DAT_00375fa4, DAT_00375ff4, DAT_00375fe0, line); for (;;) {} } } while (0)
struct Ent { char pad[48]; float x; float y; char pad2[8]; };
struct Src { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual Ent *v4(); };
struct Self { Src *src; int m4; int m8; int pad[2]; int m14; int m18; };
static inline float Radians(float degrees)
{
  return 0.017453292f * degrees;
}
extern "C" float FUN_00049cb4(Self *s)
{
  if (s->m8 >= 0) {
    HST_ASSERT(s->m14 >= 0, 281);
    if (s->m18 >= 0) {
      Ent &e = s->src->v4()[s->m14];
      float a = Radians(-e.y);
      a *= 0.57f;
      return a;
    } else {
      Ent &e = s->src->v4()[s->m14];
      return Radians(-e.x);
    }
  }
  return 0.7853982f;
}
