/* HSTMATCH module=hstp_trans_main.prx start=0x0016947c end=0x00169698 symbol=FUN_0016947c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the key is read from a record; exact match verified; names and types await human review. */
/* Builds the order of the hints once: DAT_003e974c gets their numbers sorted by key, DAT_003e9b4c the rank of each from 1.
   A hint that is missing has the number 0x101, whose rank lands in the key table behind the ranks, as in the game. */
#define HINTS 256
#define NO_HINT 0x101
#define NO_KEY 9999

typedef struct Hint {
  signed char kind;             /* 0x00 negative: not used */
  char pad01[0x24 - 1];
  int key;                      /* 0x24 */
} Hint;

extern unsigned char DAT_003ea44c;
extern int DAT_003e974c[HINTS];
extern int DAT_003e9b4c[HINTS];
extern int DAT_003e9f4c[HINTS];
extern Hint *FUN_00169290(int, int);

void FUN_0016947c(int context)
{
  if (DAT_003ea44c == 0) {
    DAT_003ea44c = 1;
    for (int k = 0; k < HINTS; k++) {
      Hint *p = FUN_00169290(context, k);
      if (p != 0 && p->kind >= 0) {
        DAT_003e974c[k] = k;
        DAT_003e9f4c[k] = p->key;
      } else {
        DAT_003e974c[k] = NO_HINT;
        DAT_003e9f4c[k] = NO_KEY;
      }
      DAT_003e9b4c[k] = 0;
    }
    for (int i = 0; i < HINTS; i++) {
      for (int j = i + 1; j < HINTS; j++) {
        if (DAT_003e9f4c[i] > DAT_003e9f4c[j]) {
          int t = DAT_003e9f4c[i];
          DAT_003e9f4c[i] = DAT_003e9f4c[j];
          DAT_003e9f4c[j] = t;
          t = DAT_003e974c[i];
          DAT_003e974c[i] = DAT_003e974c[j];
          DAT_003e974c[j] = t;
        }
      }
    }
    for (int m = 0; m < HINTS; m++) {
      DAT_003e9b4c[DAT_003e974c[m]] = m + 1;
    }
  }
}
