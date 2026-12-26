/* HSTMATCH module=hstp_trans_main.prx start=0x00299d10 end=0x00299d58 symbol=FUN_00299d10 lang=c++ */
/* Clone of src/eboot/dispatch_request_002885dc.cpp (hstclone.py tag s10170158a1r2s): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Request {
  int *local_20;
  char buffer[4];
  int tag;
  int count;
  int value;
  float f;
} __attribute__((aligned(16)));

extern "C" void FUN_0029ace0(char *, int *, int **, int *);

extern "C" void FUN_00299d10(void *self, int value, int count, float f)
{
  struct Request request;
  if (count > 0) {
    request.tag = 0x57;
    request.value = value;
    request.count = count;
    request.f = f;
    request.local_20 = (int *)((char *)self + 0x68);
    FUN_0029ace0(request.buffer, (int *)((char *)self + 0x64), &request.local_20, &request.tag);
  }
}
