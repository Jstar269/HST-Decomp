/* HSTMATCH module=EBOOT.BIN start=0x0006e110 end=0x0006e28c symbol=FUN_0006e110 lang=c99 */
/* Clone of src/sharing_main/FUN_0006f80c.c (hstclone.py tag u1ae) corrected by an AI agent (Codex, gpt-6.3-astra): write the four quad corners through the active vertex buffer; exact match verified; names and types await human review. */
#include "hst/types.h"

extern float DAT_00331c30;
extern void FUN_0005a650();
extern void FUN_0005a670();

typedef struct QuadVertex {
    u8 color[4];
    float u;
    float v;
    float q;
    float x;
    float y;
    float z;
} QuadVertex;

typedef struct QuadBuffer {
    char pad00[0x54];
    int current;
    char pad58[0xc];
    QuadVertex *buffers[3];
} QuadBuffer;

typedef struct Quad {
    char pad00[0x4];
    QuadBuffer *buffer;
} Quad;

static inline QuadVertex *Lookup(QuadBuffer *base)
{
  return base->buffers[base->current];
}

void FUN_0006e110(float param_1,float param_2,Quad *quad)
{
  float uVar1;
  QuadBuffer *buffer;

  if (quad->buffer != 0) {
    FUN_0005a650(quad->buffer);
    uVar1 = DAT_00331c30;
    buffer = quad->buffer;
    Lookup(buffer)[0].x = -param_1;
    Lookup(buffer)[0].y = uVar1;
    Lookup(buffer)[0].z = param_2;
    uVar1 = DAT_00331c30;
    buffer = quad->buffer;
    Lookup(buffer)[1].x = param_1;
    Lookup(buffer)[1].y = uVar1;
    Lookup(buffer)[1].z = param_2;
    uVar1 = DAT_00331c30;
    buffer = quad->buffer;
    Lookup(buffer)[2].x = -param_1;
    Lookup(buffer)[2].y = uVar1;
    Lookup(buffer)[2].z = -param_2;
    uVar1 = DAT_00331c30;
    buffer = quad->buffer;
    Lookup(buffer)[3].x = param_1;
    Lookup(buffer)[3].y = uVar1;
    Lookup(buffer)[3].z = -param_2;
    FUN_0005a670(quad->buffer,4);
  }
}
