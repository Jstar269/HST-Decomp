/* HSTMATCH module=hstp_trans_main.prx start=0x002918e4 end=0x00291b18 symbol=FUN_002918e4 lang=c99 */
/* Reconstruction by an AI agent: port of name_report_002805fc.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern char DAT_002d10d4;
extern char DAT_002d10d0;
extern char DAT_002d10cc;
extern const char DAT_003a7734[];
extern const char DAT_003a77a0[];
extern const char DAT_003a7774[];
extern const char DAT_003a77ac[];
extern const char DAT_003a77bc[];
extern int DAT_003ea8ec;

typedef struct Limits {
  char pad0[8];
  int unk8;     /* 0x08 compared with 0x11 */
} Limits;

typedef struct Texts {
  char pad0[0xc0];
  char **table; /* 0xc0 block holding the text pointers at [16] (+0x40) and [17] (+0x44) */
  int count;    /* 0xc4 compared with 0x11/0x12 */
} Texts;

typedef struct Node {
  char pad0[4];
  int unk4;     /* 0x04 zero selects the first fallback text */
  Limits *limits; /* 0x08 */
  Texts *texts;   /* 0x0c */
} Node;

extern void FUN_002918a8(const char *, ...);
extern Node *FUN_001991d4(int);
extern void FUN_0011e940(int, int, void *, int, int);
extern void FUN_000143b0(int, void *, ...);

/* Picks a text for the message (one of three fallbacks or a table entry) and passes it on; the first arm
   also formats it into the buffer. */
void FUN_002918e4(int buf, int useAlt, int formatToBuf, int arg)
{
  Node *n;
  char *text;

  if (formatToBuf != 0) {
    if (!arg) {
      FUN_002918a8(DAT_003a7734, DAT_003a77a0, DAT_003a7774, 261);
      for (;;) {}
    }
    if (!buf) {
      FUN_002918a8(DAT_003a7734, DAT_003a77ac, DAT_003a7774, 262);
      for (;;) {}
    }
    n = FUN_001991d4(0x11);
    if (n->unk4 == 0)
      text = &DAT_002d10d4;
    else if (n->limits->unk8 < 0x11)
      text = &DAT_002d10d0;
    else if (n->texts->count < 0x12)
      text = &DAT_002d10cc;
    else
      text = n->texts->table[0x11];
    FUN_000143b0(buf, text, arg);
    FUN_0011e940(DAT_003ea8ec, 6, (void *)buf, 0, 0);
  } else if (useAlt != 0) {
    n = FUN_001991d4(0x11);
    if (n->unk4 == 0)
      text = &DAT_002d10d4;
    else if (n->limits->unk8 < 0x11)
      text = &DAT_002d10d0;
    else if (n->texts->count < 0x11)
      text = &DAT_002d10cc;
    else
      text = n->texts->table[0x10];
    FUN_0011e940(DAT_003ea8ec, 6, text, 0, 0);
    if (buf != 0)
      FUN_000143b0(buf, text);
  } else {
    FUN_002918a8(DAT_003a77bc);
    n = FUN_001991d4(0x11);
    if (n->unk4 == 0)
      text = &DAT_002d10d4;
    else if (n->limits->unk8 < 0x11)
      text = &DAT_002d10d0;
    else if (n->texts->count < 0x11)
      text = &DAT_002d10cc;
    else
      text = n->texts->table[0x10];
    FUN_0011e940(DAT_003ea8ec, 6, text, 0, 0);
  }
}
