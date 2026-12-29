/* HSTMATCH module=EBOOT.BIN start=0x0006dc58 end=0x0006ddb4 symbol=FUN_0006dc58 lang=c99 */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): pack the four color channels of a 28-byte vertex; exact match verified; names and types await human review. */
#include "hst/types.h"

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
    u32 current;
    char pad58[0xc];
    QuadVertex *buffers[3];
} QuadBuffer;

void FUN_0006dc58(QuadBuffer *buffer, int idx, float *v)
{
    buffer->buffers[buffer->current][idx].color[0] = (u8)(u32)v[0];
    buffer->buffers[buffer->current][idx].color[1] = (u8)(u32)v[1];
    buffer->buffers[buffer->current][idx].color[2] = (u8)(u32)v[2];
    buffer->buffers[buffer->current][idx].color[3] = (u8)(u32)(v[3] * 1.9921875f);
}
