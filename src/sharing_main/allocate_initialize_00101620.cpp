/* HSTMATCH module=hstp_trans_main.prx start=0x00101620 end=0x001016c0 symbol=FUN_00101620 lang=c++ */
/* Clone of src/eboot/allocate_initialize_000fbee4.cpp (hstclone.py tag u1r1s), corrected by an AI agent (Codex, gpt-6.3-astra): initialized the two subobjects and scalar defaults through named members; exact match verified; names and types await human review. */
extern "C" void FUN_001017dc(void *);
extern "C" void FUN_00056cac(void *);
extern "C" void FUN_00101748(void *,void *);
extern "C" void FUN_001016c0(void *,void *);
extern "C" char DAT_003b0a68;
extern "C" char DAT_002cc260;

struct NewObject {
  void *vtbl;             /* 0x00 */
  char pad4[0x2c];
  char sub30[0x40];       /* 0x30 sub-object */
  int unk70;              /* 0x70 */
  int unk74;              /* 0x74 -1 when unset */
  float unk78;            /* 0x78 */
  float unk7c;            /* 0x7c */
  char sub80[0x40];       /* 0x80 sub-object */
  unsigned value;         /* 0xc0 */
  char padc4[0xc];
  NewObject(unsigned v) {
    FUN_001017dc(this);
    FUN_00056cac(sub30);
    vtbl = &DAT_003b0a68;
    unk70 = 0;
    unk74 = 0xffffffff;
    unk78 = 1.0f;
    unk7c = 1.0f;
    FUN_00056cac(sub80);
    value = v;
    FUN_00101748(this,&DAT_002cc260);
    FUN_001016c0(sub80,&DAT_002cc260);
  }
};

/* Allocate and construct the object with `value`; clears *out. */
extern "C" NewObject *FUN_00101620(unsigned, unsigned value, unsigned char *out) {
  *out = 0;
  return new NewObject(value);
}
