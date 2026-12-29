/* HSTMATCH module=hstp_trans_main.prx start=0x002c00bc end=0x002c0154 symbol=FUN_002c00bc lang=c++ */
/* Clone of src/eboot/init_channel_slots_002b066c.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: added empty Tag temporary by value and float parameter for subobject configuration; readability pass; exact match verified; names and types await human review. */
#define CHANNEL_COUNT 10

struct Tag {};

/* One per-channel entry (12 bytes); only the word at +4 is read. */
struct Channel {
  char pad0[4];
  int arg;       /* 0x4 passed on to the channel setup */
  char pad8[4];
};

struct Obj {
  char pad_0[0x3c];
  char base[0x54];                /* 0x3c embedded sub-object, set up first */
  char flag90;                    /* 0x90 */
  char pad_91[7];
  Channel channels[CHANNEL_COUNT]; /* 0x98 */
  char pad_110[0x27c];
  void *sub;                      /* 0x38c optional child, configured when present */
};

extern "C" void FUN_00108f54(void *, int);
extern "C" void FUN_002c34e4(void *, int, Tag);
extern "C" void FUN_00108e6c(void *, float);
extern "C" void FUN_001090f4(void *, int);

extern "C" void FUN_002c00bc(Obj *self)
{
  FUN_00108f54(&self->base, 1);
  self->flag90 = 1;
  int i = 0;
  do {
    FUN_002c34e4(&self->channels[i], self->channels[i].arg, Tag());
    i++;
  } while (i < CHANNEL_COUNT);

  if (self->sub != 0) {
    FUN_00108e6c(self->sub, 100000.0f);
    FUN_001090f4(self->sub, -1);
  }
}
