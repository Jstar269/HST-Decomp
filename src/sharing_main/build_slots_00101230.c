/* HSTMATCH module=hstp_trans_main.prx start=0x00101230 end=0x00101334 symbol=FUN_00101230 lang=c99 */
/* Clone of src/eboot/build_slots_000fbaf4.c (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

typedef struct {
  char pad[0x3c];
  void *f3c;
  void *slots[6];
} Obj;

extern void *FUN_00000bcc(unsigned int size);
extern void *FUN_000518d4(void *mem);
extern void FUN_00051ad8(void *obj, char *name, int flag);
extern void FUN_00051d38(void *obj, float value);
extern void *FUN_0010873c(void *obj);
extern void FUN_00109a44(void *obj, char *name, int flag);
extern void FUN_00108e6c(void *obj, float value);
extern void FUN_001090f4(void *obj, int mode);
extern void FUN_00108f54(void *obj, int flag);
extern unsigned char DAT_003e19f8;
extern char DAT_0037f144[];
extern char *const DAT_002d0fcc[];

void FUN_00101230(Obj *self)
{
  if (DAT_003e19f8 != 0) {
    int i = 0;
    Obj *p = self;
    char *const *src = DAT_002d0fcc;
    do {
      void *obj = FUN_00000bcc(72);
      if (obj != 0)
        obj = FUN_000518d4(obj);
      p->slots[0] = obj;
      FUN_00051ad8(obj, *src, 0);
      FUN_00051d38(p->slots[0], 100000.0f);
      i++;
      p = (Obj *)((char *)p + 4);
      src++;
    } while (i < 6);
    void *q = FUN_00000bcc(84);
    if (q != 0)
      q = FUN_0010873c(q);
    self->f3c = q;
    FUN_00109a44(q, DAT_0037f144, 0);
    FUN_00108e6c(self->f3c, 100000.0f);
    FUN_001090f4(self->f3c, -1);
    FUN_00108f54(self->f3c, 1);
  }
}
