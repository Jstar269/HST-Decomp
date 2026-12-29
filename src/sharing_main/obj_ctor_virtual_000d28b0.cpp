/* HSTMATCH module=hstp_trans_main.prx start=0x000d28b0 end=0x000d2984 symbol=FUN_000d28b0 lang=c++ */
/* Clone of src/eboot/obj_ctor_virtual_000cecb4.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a1/v0) corrected by an AI agent: base ctor receives this, virtual slot 2 call, FUN_000587ac takes a float first argument; readability pass; exact match verified; names and types await human review. */
extern char DAT_003b07c4[];
extern char DAT_0037ce44[];
extern char DAT_0037ce4c[];
extern "C" void FUN_000143b0(char *, char *, int);
extern "C" void FUN_000577ec(void *);
extern "C" void FUN_00057ff4(void *, int, char *, int, int);
extern "C" void FUN_000587ac(float, void *, int, int);
extern "C" void FUN_00059ac0(void *, int, int);

#define PATH_BUF_SIZE 256
#define NO_INDEX (-1)

/* Model object: slot 2 of its vtable opens the first resource file. */
struct Obj {
  virtual void v0();
  virtual void v1();
  virtual void v2(char *, int, int, int, int, int);
  char pad04[0xbc];
  char unkc0;        /* 0xc0 cleared by the constructor */
  char padc1[0xef];
  int unk1b0;        /* 0x1b0 cleared by the constructor */
};

/* Constructor: builds the two resource paths from the base name (the two format strings are "%s.i3r" and "%s.i3m"), opens both and resets the state. */
extern "C" Obj *FUN_000d28b0(Obj *self, int base_name)
{
  char path[PATH_BUF_SIZE];
  FUN_000577ec(self);
  *(char **)self = DAT_003b07c4;
  self->unk1b0 = 0;
  FUN_000143b0(path, DAT_0037ce44, base_name);
  self->v2(path, 0, 0, 0, 0, 0);
  FUN_000143b0(path, DAT_0037ce4c, base_name);
  FUN_00057ff4(self, 0, path, 0, 0);
  FUN_000587ac(0.0f, self, 0, 0);
  FUN_00059ac0(self, 0, NO_INDEX);
  self->unkc0 = 0;
  return self;
}
