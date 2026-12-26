/* HSTMATCH module=hstp_trans_main.prx start=0x000dbff4 end=0x000dc138 symbol=FUN_000dbff4 lang=c99 */
/* Reconstruction by an AI agent: port of sig_sync_000d8228.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern char DAT_0037d37c[], DAT_0037d438[], DAT_0037d3c0[];
extern void FUN_000dbf00(const char *, ...);


struct Obj {
  short src[6];
  char pad[0x67 - 0x0c];
  unsigned char key;
  char pad2[0xa4 - 0x68];
  float values[5];
  int sig;
  short cur[6];
};

extern float DAT_0037d3e8[][5];
void FUN_000dbf2c(struct Obj *, int *);

/* steer=pragma:opt_unroll_loops - retail copies the arrays in counted loops. */
#pragma push
#pragma opt_unroll_loops off
void FUN_000dbff4(struct Obj *self)
{
  int local[5];
  int changed;
  unsigned i;


  changed = self->sig != self->key;
  if (!changed) {
    i = 0;
    do {
      if (self->cur[i] != self->src[i]) {
        changed = 1;
        break;
      }
      i++;
    } while (i < 6);
  }
  if (changed) {
    unsigned idx = 0;
    do {
      self->cur[idx] = self->src[idx];
      idx++;
    } while (idx < 6);
    self->sig = -1;
    {
      unsigned k = 0;
      do {
        self->values[k++] = 0.0f;
      } while (k < 5);
    }
    self->sig = self->key;
    FUN_000dbf2c(self, local);
    {
      unsigned j = 0;
      int *l = local;
      do {
        if (*l < 0 || (unsigned)*l >= 4) {
            FUN_000dbf00(DAT_0037d37c, DAT_0037d438, DAT_0037d3c0, 230);
            for (;;) {}
        }
        self->values[j] = DAT_0037d3e8[*l][j];
        l++;
        j++;
      } while (j < 5);
    }
  }
}
#pragma pop
