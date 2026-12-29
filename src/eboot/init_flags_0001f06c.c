/* HSTMATCH module=EBOOT.BIN start=0x0001f06c end=0x0001f0f0 symbol=FUN_0001f06c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the list head and initial flags; exact match verified; names and types await human review. */
typedef struct Link {
  struct Link *next;
  struct Link *prev;
} Link;

typedef struct {
  void *vtable;
  int magic;
  int unk8;
  Link head;
  Link *first;
  Link *last;
  int count;
  char unk20, unk21;
  char pad22[2];
  char unk24, unk25;
  char pad26[2];
  int unk28;
  char unk2c, unk2d;
  char pad2e[2];
  int unk30;
  char unk34, unk35;
  char pad36[2];
  int unk38;
} Object;

extern char DAT_00306f60[];
extern void FUN_0001f848(int *);

Object *FUN_0001f06c(Object *self)
{
  self->vtable = DAT_00306f60;
  FUN_0001f848(&self->unk8);
  self->magic = 0x1234567;
  self->first = &self->head;
  self->last = &self->head;
  self->count = 0;
  self->unk20 = 1;
  self->unk21 = 1;
  self->unk24 = 1;
  self->unk25 = 1;
  self->unk28 = 0;
  self->unk2c = 1;
  self->unk2d = 1;
  self->unk30 = 0;
  self->unk34 = 1;
  self->unk35 = 1;
  self->unk38 = 0;
  return self;
}
