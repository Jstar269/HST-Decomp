/* HSTMATCH module=hstp_trans_main.prx start=0x002414c8 end=0x002415f8 symbol=FUN_002414c8 lang=c++ */
/* Clone of src/eboot/singleton_ctor_002313c8.cpp (hstclone.py tag c21sn4s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): names and constants; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the setter tests the value it has just stored with a one-case switch; an if folds the constant. */
#define TARGET_SIZE 0x418 /* size of the object the holder creates */
#define LOCK_MODE 1

/* Object the holder creates; slot 1 is the notification. */
struct Target {
  virtual void m0();
  virtual void m1();
};

struct Holder {
  Target *target;
  int pending;
  unsigned char flag;
  /* Store the pending state; clearing it notifies the target. */
  void SetPending(int v)
  {
    pending = v;
    switch (pending) {
    case 0:
      target->m1();
      break;
    }
  }
};

extern "C" {
extern char DAT_003b2aec[];
extern void *DAT_003f3990;
extern Holder *DAT_003f398c;  /* the singleton holder */
extern char DAT_003b7ebc[];
extern char DAT_0039bf14[];
void FUN_0001ec44(void *);
void FUN_0001c684(void *, int, char *);
void FUN_0001c73c(void *);
Target *FUN_0023ced0(void *, unsigned char);
}

/* Constructor of the owner of the singleton: create the holder and its target on first use, then clear a pending state. */
extern "C" void *FUN_002414c8(void *self, unsigned char flag)
{
  FUN_0001ec44(self);
  *(void **)self = DAT_003b2aec;
  DAT_003f3990 = self;
  if (DAT_003f398c == 0) {
    Holder *holder = new Holder;
    if (holder != 0) {
      holder->target = 0;
      DAT_003f398c = holder;
      holder->flag = flag;
      FUN_0001c684(DAT_003b7ebc, LOCK_MODE, DAT_0039bf14);
      void *mem = ::operator new(TARGET_SIZE);
      Target *target = (Target *)mem;
      if (mem != 0)
        target = FUN_0023ced0(mem, holder->flag);
      holder->target = target;
      FUN_0001c73c(DAT_003b7ebc);
      holder->SetPending(1);
    }
  }
  Holder *current = DAT_003f398c;
  if (current->pending == 1)
    current->SetPending(0);
  return self;
}
