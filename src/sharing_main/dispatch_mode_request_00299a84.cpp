/* HSTMATCH module=hstp_trans_main.prx start=0x00299a84 end=0x00299b48 symbol=FUN_00299a84 lang=c++ */
/* Clone of src/eboot/dispatch_mode_request_00288350.cpp (hstclone.py tag u6cr1s): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: modeled the virtual interface and aligned request context; exact match verified; names and types await human review. */
struct Device {
  virtual int unused0(); virtual int unused1(); virtual int unused2(); virtual int unused3();
  virtual int unused4(); virtual int unused5(); virtual int unused6(); virtual int unused7();
  virtual int unused8(); virtual int unused9(); virtual int unused10(); virtual int mode();
};
struct Request {
  int *local_20;
  char buffer[4];
  int tag;
  int index;
  int value;
} __attribute__((aligned(16)));
extern "C" int *FUN_0029a220(Device *);
extern "C" void FUN_00132cd8(int *, int, int);
extern "C" void FUN_0029ace0(char *, int *, int **, int *);
extern "C" void FUN_00299a84(Device *self, int param_2, int param_3)
{
  bool matched;
  int mode;
  struct Request request;
  mode = self->mode();
  matched = mode == 2;
  if (!matched) {
    mode = self->mode();
    matched = mode == 3;
  }
  if (matched) {
    if (param_3 < 1) {
      int *value = FUN_0029a220(self);
      FUN_00132cd8(value, param_2, 1);
    } else {
      request.tag = 0x52;
      request.local_20 = (int *)((char *)self + 0x68);
      request.index = param_3;
      request.value = param_2;
      FUN_0029ace0(request.buffer, (int *)((char *)self + 0x64), &request.local_20, &request.tag);
    }
  }
}




