/* HSTMATCH module=hstp_trans_main.prx start=0x00049280 end=0x000492ac symbol=FUN_00049280 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): signed words and a float in place of their bit patterns; exact match verified; names and types await human review. */

struct Unk_00049280 {
    char pad0[8];
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    float unk20;            /* 0x20 a depth */
};

void FUN_00049280(struct Unk_00049280 *self)
{
  self->unk8 = -1;
  self->unkc = -1;
  self->unk10 = -1;
  self->unk14 = -1;
  self->unk18 = -1;
  self->unk1c = -1;
  self->unk20 = 65534.0f;
}
