/* HSTMATCH module=hstp_trans_main.prx start=0x000dec80 end=0x000decd4 symbol=FUN_000dec80 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): documented how the forward iterator tag selects range insertion for six-byte elements; exact match verified; names and types await human review. */
struct in_tag {};
struct fwd_tag : in_tag {};
struct Elem_000dec80 { short a, b, c; };
struct Vec_000dec80 { Elem_000dec80 *data; int size; int cap; };
extern "C" void FUN_000ddc8c(Vec_000dec80 *, Elem_000dec80 *, Elem_000dec80 *, fwd_tag);

extern "C" Vec_000dec80 *FUN_000dec80(Vec_000dec80 *v, Vec_000dec80 *o)
{
  v->data = 0;
  v->size = 0;
  v->cap = 0;
  FUN_000ddc8c(v, o->data, o->data + o->size, fwd_tag());
  return v;
}
