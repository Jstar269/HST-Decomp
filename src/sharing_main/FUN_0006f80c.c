/* HSTMATCH module=hstp_trans_main.prx start=0x0006f80c end=0x0006f988 symbol=FUN_0006f80c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v15) corrected by an AI agent (Codex, gpt-6.3-astra): write the four quad corners through the active vertex buffer; exact match verified; names and types await human review. */
#include "hst/types.h"

extern float DAT_003daf70;
extern void FUN_0005b3a0();
extern void FUN_0005b3fc();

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

void FUN_0006f80c(float param_1,float param_2,Quad *quad)
{
  float uVar1;
  QuadBuffer *buffer;

  if (quad->buffer != 0) {
    FUN_0005b3a0(quad->buffer);
    uVar1 = DAT_003daf70;
    buffer = quad->buffer;
    Lookup(buffer)[0].x = -param_1;
    Lookup(buffer)[0].y = uVar1;
    Lookup(buffer)[0].z = param_2;
    uVar1 = DAT_003daf70;
    buffer = quad->buffer;
    Lookup(buffer)[1].x = param_1;
    Lookup(buffer)[1].y = uVar1;
    Lookup(buffer)[1].z = param_2;
    uVar1 = DAT_003daf70;
    buffer = quad->buffer;
    Lookup(buffer)[2].x = -param_1;
    Lookup(buffer)[2].y = uVar1;
    Lookup(buffer)[2].z = -param_2;
    uVar1 = DAT_003daf70;
    buffer = quad->buffer;
    Lookup(buffer)[3].x = param_1;
    Lookup(buffer)[3].y = uVar1;
    Lookup(buffer)[3].z = -param_2;
    FUN_0005b3fc(quad->buffer,4);
  }
}
