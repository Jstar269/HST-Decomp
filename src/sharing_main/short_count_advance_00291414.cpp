/* HSTMATCH module=hstp_trans_main.prx start=0x00291414 end=0x002914f0 symbol=FUN_00291414 lang=c++ */
/* Clone of src/eboot/short_count_advance_0027ffa0.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Node {
  int f0;
  short s4;
  short s6;
  short s8;
  void SetX(short x) {
    short dx = x - s4;
    s4 = x;
    s8 += dx;
  }
};

struct Obj {
  Node *node;
  short pos;
  short pad;
  unsigned int count;
  unsigned char flag;
};

extern "C" extern unsigned char DAT_002db050[];

extern "C" void FUN_00291414(Obj *o, float scale)
{
  if (o->count >= 21) {
    o->node->SetX(o->pos);
  } else {
    int d = (short)((float)DAT_002db050[o->count % 21] * scale);
    if (o->flag != 0)
      d = (short)-d;
    o->node->SetX((short)(o->pos + (short)d));
    o->count++;
  }
}
