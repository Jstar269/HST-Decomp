/* HSTMATCH module=EBOOT.BIN start=0x0004fe04 end=0x0004ff14 symbol=FUN_0004fe04 lang=c99 */
/* Reconstruction by an AI agent: port of i3d_texture_release_000506b8.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d0e60[];
void FUN_0004ea98(const char *, ...);
void FUN_00050d8c(void *, int);
void FUN_00049194(void);
void FUN_000491cc(void);
int FUN_00033998(void *);
void FUN_000009e4(void *);

typedef struct {
  char *name;
  int a;
  int b;
  int c;
} Entry;

typedef struct {
  char data[0xa0];
} Picture;

typedef struct {
  char pad0[0x204];
  Entry entries[576];
  Picture pics[576];
  char names[576][6];
  short refCnt[576];
  int count;
} TexArray;

void FUN_0004fe04(TexArray *t, int texID)
{
  if (texID >= 0 && texID < 576) {
    if (--t->refCnt[texID] == 0) {
      Entry *e;
      int err;
      FUN_00050d8c(t, 1);
      e = &t->entries[texID];
      FUN_00049194();
      err = FUN_00033998(&t->pics[texID]);
      if (err != 0) {
        FUN_0004ea98(DAT_002d0e60, err);
      }
      t->count--;
      FUN_000009e4(e->name);
      e->name = t->names[texID];
      e->a = 0;
      e->b = 0;
      e->c = 0;
      FUN_000491cc();
    }
  }
}
