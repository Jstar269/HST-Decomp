/* HSTMATCH module=EBOOT.BIN start=0x0015ced4 end=0x0015d0f0 symbol=FUN_0015ced4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the key is read from a record; exact match verified; names and types await human review. */
/* Builds the order of the hints once: DAT_0034040c gets their numbers sorted by key, DAT_0034080c the rank of each from 1.
   A hint that is missing has the number 0x101, whose rank lands in the key table behind the ranks, as in the game. */
#define HINTS 256
#define NO_HINT 0x101
#define NO_KEY 9999

typedef struct Hint {
  signed char kind;             /* 0x00 negative: not used */
  char pad01[0x24 - 1];
  int key;                      /* 0x24 */
} Hint;

extern unsigned char DAT_0034110c;
extern int DAT_0034040c[HINTS];
extern int DAT_0034080c[HINTS];
extern int DAT_00340c0c[HINTS];
extern Hint *FUN_0015cce8(int, int);

void FUN_0015ced4(int context)
{
  if (DAT_0034110c == 0) {
    DAT_0034110c = 1;
    for (int k = 0; k < HINTS; k++) {
      Hint *p = FUN_0015cce8(context, k);
      if (p != 0 && p->kind >= 0) {
        DAT_0034040c[k] = k;
        DAT_00340c0c[k] = p->key;
      } else {
        DAT_0034040c[k] = NO_HINT;
        DAT_00340c0c[k] = NO_KEY;
      }
      DAT_0034080c[k] = 0;
    }
    for (int i = 0; i < HINTS; i++) {
      for (int j = i + 1; j < HINTS; j++) {
        if (DAT_00340c0c[i] > DAT_00340c0c[j]) {
          int t = DAT_00340c0c[i];
          DAT_00340c0c[i] = DAT_00340c0c[j];
          DAT_00340c0c[j] = t;
          t = DAT_0034040c[i];
          DAT_0034040c[i] = DAT_0034040c[j];
          DAT_0034040c[j] = t;
        }
      }
    }
    for (int m = 0; m < HINTS; m++) {
      DAT_0034080c[DAT_0034040c[m]] = m + 1;
    }
  }
}
