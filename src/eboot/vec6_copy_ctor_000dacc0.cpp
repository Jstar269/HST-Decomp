/* HSTMATCH module=EBOOT.BIN start=0x000dacc0 end=0x000dad14 symbol=FUN_000dacc0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): documented how the forward iterator tag selects range insertion for six-byte elements; exact match verified; names and types await human review. */
struct in_tag {};
struct fwd_tag : in_tag {};
struct Elem_000dacc0 { short a, b, c; };
struct Vec_000dacc0 { Elem_000dacc0 *data; int size; int cap; };
extern "C" void FUN_000d9ccc(Vec_000dacc0 *, Elem_000dacc0 *, Elem_000dacc0 *, fwd_tag);

extern "C" Vec_000dacc0 *FUN_000dacc0(Vec_000dacc0 *v, Vec_000dacc0 *o)
{
  v->data = 0;
  v->size = 0;
  v->cap = 0;
  FUN_000d9ccc(v, o->data, o->data + o->size, fwd_tag());
  return v;
}
