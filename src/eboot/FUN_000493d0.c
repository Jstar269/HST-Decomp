/* HSTMATCH module=EBOOT.BIN start=0x000493d0 end=0x000493fc symbol=FUN_000493d0 lang=c99 */
/* Clone of src/sharing_main/FUN_00049280.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): signed words and a float in place of their bit patterns; exact match verified; names and types await human review. */

struct Unk_000493d0 {
    char pad0[8];
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    float unk20;            /* 0x20 a depth */
};

void FUN_000493d0(struct Unk_000493d0 *self)
{
  self->unk8 = -1;
  self->unkc = -1;
  self->unk10 = -1;
  self->unk14 = -1;
  self->unk18 = -1;
  self->unk1c = -1;
  self->unk20 = 65534.0f;
}
