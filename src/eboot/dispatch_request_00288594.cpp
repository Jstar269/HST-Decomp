/* HSTMATCH module=EBOOT.BIN start=0x00288594 end=0x002885dc symbol=FUN_00288594 lang=c++ */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): pass the request count and list sentinel by address; exact match verified; names and types await human review. */
typedef struct RequestQueue {
    char pad00[0x64];
    int count;
    int sentinel;
} RequestQueue;

struct Request {
  int *local_20;
  char buffer[4];
  int tag;
  int count;
  int value;
  float f;
} __attribute__((aligned(16)));

extern "C" void FUN_00289544(char *, int *, int **, int *);

extern "C" void FUN_00288594(RequestQueue *self, int value, int count, float f)
{
  struct Request request;
  if (count > 0) {
    request.tag = 0x56;
    request.value = value;
    request.count = count;
    request.f = f;
    request.local_20 = &self->sentinel;
    FUN_00289544(request.buffer, &self->count, &request.local_20, &request.tag);
  }
}
