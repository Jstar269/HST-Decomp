/* HSTMATCH module=EBOOT.BIN start=0x002aa3f0 end=0x002aa444 symbol=FUN_002aa3f0 lang=c++ */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): select the embedded vector by index, and by an AI agent (Claude Code, claude-opus-5-6): name the array before the element is taken; exact match verified; names and types await human review. */
struct in_tag {};
struct fwd_tag : in_tag {};
struct Vec { int *data; int size; int cap; };
struct Obj { char pad[0x30ec]; Vec v[2]; };
extern "C" void FUN_000d5304(Vec *, int *, int *, fwd_tag);

extern "C" void FUN_002aa3f0(Vec *out, Obj *o, int flag)
{
  out->data = 0;
  out->size = 0;
  out->cap = 0;
  unsigned char i = (flag != 0) ^ 1;
  Vec *v = o->v;
  Vec *s = &v[i];
  FUN_000d5304(out, s->data, s->data + s->size, fwd_tag());
}
