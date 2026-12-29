/* HSTMATCH module=EBOOT.BIN start=0x0019dc20 end=0x0019dd0c symbol=FUN_0019dc20 lang=c99 data=0x002e1b68 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use equipment fields, three-byte slots and the name buffer; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002e1b68-0x002e1b69) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

struct Equipment {
  short values[6];
  char unkc, unkd, unke;
  char pad0f[0x7c - 0xf];
  char unk7c;
  char slots[][3];
};

struct EquipmentRow {
  char pad00[0xc];
  unsigned char unkc, unkd;
};

struct Obj {
  char pad00[4];
  struct Equipment *f4;
  char pad08[8];
  char name[];
};

char *FUN_000149a8(char *, const char *);
struct EquipmentRow *FUN_00193474(int);

void FUN_0019dc20(struct Obj *self, int x, short p3, short p4, short p5, short p6, short p7,
                  unsigned char p8, unsigned int p9, int p10, char *p11)
{
  struct EquipmentRow *rec;

  if (self->f4 != 0) {
    self->f4->values[0] = (short)x;
    self->f4->values[1] = p3;
    self->f4->values[2] = p4;
    self->f4->values[3] = p5;
    self->f4->values[4] = p6;
    self->f4->values[5] = p7;
    self->f4->slots[p10][0] = p8;
    self->f4->unk7c = p9;
  }
  if (p11 != 0) {
    FUN_000149a8(self->name, p11);
  } else {
    FUN_000149a8(self->name, "");
  }
  if (x >= 0 && x < 0xf) {
    rec = FUN_00193474(x);
    self->f4->unke = 3;
    self->f4->unkc = rec->unkc;
    self->f4->unkd = rec->unkd;
  }
}
