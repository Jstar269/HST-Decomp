/* HSTMATCH module=hstp_trans_main.prx start=0x002b9bac end=0x002b9c00 symbol=FUN_002b9bac lang=c++ */
/* Clone of src/eboot/vec_copy_from_selected_002aa3f0.cpp (hstclone.py tag s10170158a4r1s) corrected by an AI agent (Codex, gpt-6.3-astra): select the embedded vector by index, and by an AI agent (Claude Code, claude-opus-5-6): name the array before the element is taken; exact match verified; names and types await human review. */
struct in_tag {};
struct fwd_tag : in_tag {};
struct Vec { int *data; int size; int cap; };
struct Obj { char pad[0x30ec]; Vec v[2]; };
extern "C" void FUN_000d8ff4(Vec *, int *, int *, fwd_tag);

extern "C" void FUN_002b9bac(Vec *out, Obj *o, int flag)
{
  out->data = 0;
  out->size = 0;
  out->cap = 0;
  unsigned char i = (flag != 0) ^ 1;
  Vec *v = o->v;
  Vec *s = &v[i];
  FUN_000d8ff4(out, s->data, s->data + s->size, fwd_tag());
}
